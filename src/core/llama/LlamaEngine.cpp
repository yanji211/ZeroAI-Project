#include "../include/core/llama/LlamaEngine.h"
#include <iostream>
#include <fstream>
#include <thread>
#include <algorithm>
#include <filesystem>
#include "llama.h"

namespace ZeroAI {

// LM Studio models directory
static const std::string LMSTUDIO_MODELS_DIR = "C:/Users/yanji211/.lmstudio/models/lmstudio-community";

LlamaEngine::LlamaEngine() = default;

LlamaEngine::~LlamaEngine() {
    Shutdown();
}

bool LlamaEngine::Initialize() {
    if (initialized_) {
        return true;
    }

    llama_backend_init();
    
    initialized_ = true;
    std::cout << "[LlamaEngine] Initialized successfully" << std::endl;
    std::cout << "[LlamaEngine] LM Studio models dir: " << LMSTUDIO_MODELS_DIR << std::endl;
    return true;
}

void LlamaEngine::Shutdown() {
    UnloadModel();
    
    if (initialized_) {
        llama_backend_free();
        initialized_ = false;
        std::cout << "[LlamaEngine] Shutdown complete" << std::endl;
    }
}

bool LlamaEngine::LoadModel(const std::string& model_path) {
    if (!initialized_) {
        std::cerr << "[LlamaEngine] Not initialized" << std::endl;
        return false;
    }

    UnloadModel();

    if (!std::filesystem::exists(model_path)) {
        std::cerr << "[LlamaEngine] Model file not found: " << model_path << std::endl;
        return false;
    }

    std::cout << "[LlamaEngine] Loading model: " << model_path << std::endl;

    llama_model_params model_params = llama_model_default_params();
    model_params.n_gpu_layers = 999;
    
    model_ = llama_load_model_from_file(model_path.c_str(), model_params);
    if (!model_) {
        std::cerr << "[LlamaEngine] Failed to load model" << std::endl;
        return false;
    }

    const llama_vocab* vocab = llama_model_get_vocab(model_);
    n_vocab_ = llama_vocab_n_tokens(vocab);
    n_embd_ = llama_model_n_embd(model_);

    llama_context_params ctx_params = llama_context_default_params();
    ctx_params.n_ctx = n_ctx_;
    ctx_params.n_batch = 512;
    ctx_params.n_ubatch = 512;
    
    ctx_ = llama_new_context_with_model(model_, ctx_params);
    if (!ctx_) {
        std::cerr << "[LlamaEngine] Failed to create context" << std::endl;
        llama_free_model(model_);
        model_ = nullptr;
        return false;
    }

    loaded_model_path_ = model_path;
    std::cout << "[LlamaEngine] Model loaded successfully:" << std::endl;
    std::cout << "  Vocab size: " << n_vocab_ << std::endl;
    std::cout << "  Embedding dim: " << n_embd_ << std::endl;
    std::cout << "  Context size: " << n_ctx_ << std::endl;

    return true;
}

void LlamaEngine::UnloadModel() {
    if (ctx_) {
        llama_free(ctx_);
        ctx_ = nullptr;
    }
    if (model_) {
        llama_free_model(model_);
        model_ = nullptr;
    }
    loaded_model_path_.clear();
    n_vocab_ = 0;
    n_embd_ = 0;
}

bool LlamaEngine::IsModelLoaded() const {
    return model_ != nullptr && ctx_ != nullptr;
}

std::string LlamaEngine::GetLoadedModelName() const {
    if (loaded_model_path_.empty()) {
        return "";
    }
    return std::filesystem::path(loaded_model_path_).filename().string();
}

std::string LlamaEngine::Generate(const std::string& prompt, const GenerationParams& params) {
    if (!IsModelLoaded()) {
        return "Error: No model loaded";
    }

    is_generating_ = true;
    stop_requested_ = false;

    const llama_vocab* vocab = llama_model_get_vocab(model_);
    std::vector<llama_token> tokens;
    tokens.resize(prompt.length() + 16);
    
    int n_tokens = llama_tokenize(vocab, prompt.c_str(), prompt.length(), 
                                   tokens.data(), tokens.size(), true, true);
    if (n_tokens < 0) {
        is_generating_ = false;
        return "Error: Tokenization failed";
    }
    tokens.resize(n_tokens);

    llama_batch batch = llama_batch_init(tokens.size(), 0, 1);
    for (size_t i = 0; i < tokens.size(); i++) {
        batch.token[i] = tokens[i];
        batch.pos[i] = i;
        batch.n_seq_id[i] = 1;
        batch.seq_id[i][0] = 0;
        batch.logits[i] = 0;
    }
    batch.logits[tokens.size() - 1] = 1;
    batch.n_tokens = tokens.size();

    if (llama_decode(ctx_, batch) != 0) {
        llama_batch_free(batch);
        is_generating_ = false;
        return "Error: Decode failed";
    }
    llama_batch_free(batch);

    std::string response;
    int n_cur = tokens.size();
    
    for (int i = 0; i < params.max_tokens && !stop_requested_; i++) {
        llama_token new_token_id = -1;
        
        float* logits = llama_get_logits_ith(ctx_, -1);
        
        float max_logit = -1e9f;
        for (llama_token token_id = 0; token_id < n_vocab_; token_id++) {
            if (logits[token_id] > max_logit) {
                max_logit = logits[token_id];
                new_token_id = token_id;
            }
        }

        if (llama_vocab_is_eog(vocab, new_token_id)) {
            break;
        }

        char buf[256];
        int n = llama_token_to_piece(vocab, new_token_id, buf, sizeof(buf), 0, true);
        if (n > 0) {
            response.append(buf, n);
        }

        llama_batch single_batch = llama_batch_init(1, 0, 1);
        single_batch.token[0] = new_token_id;
        single_batch.pos[0] = n_cur;
        single_batch.n_seq_id[0] = 1;
        single_batch.seq_id[0][0] = 0;
        single_batch.logits[0] = 1;
        single_batch.n_tokens = 1;

        if (llama_decode(ctx_, single_batch) != 0) {
            llama_batch_free(single_batch);
            break;
        }
        llama_batch_free(single_batch);

        tokens.push_back(new_token_id);
        n_cur++;
    }

    is_generating_ = false;
    return response;
}

void LlamaEngine::GenerateAsync(const std::string& prompt, const GenerationParams& params, 
                                GenerationCallback callback) {
    std::thread([this, prompt, params, callback]() {
        std::string result = Generate(prompt, params);
        if (callback) {
            callback(result, true);
        }
    }).detach();
}

void LlamaEngine::StopGeneration() {
    stop_requested_ = true;
}

bool LlamaEngine::IsGenerating() const {
    return is_generating_;
}

std::vector<ModelInfo> LlamaEngine::ScanModels(const std::string& directory) {
    return GetAvailableModels(directory);
}

std::vector<ModelInfo> LlamaEngine::GetAvailableModels(const std::string& models_dir) {
    std::vector<ModelInfo> models;
    
    std::string scan_dir = models_dir.empty() ? LMSTUDIO_MODELS_DIR : models_dir;
    
    std::cout << "[LlamaEngine] Scanning models in: " << scan_dir << std::endl;
    
    if (!std::filesystem::exists(scan_dir)) {
        std::cerr << "[LlamaEngine] Models directory not found: " << scan_dir << std::endl;
        return models;
    }

    try {
        // Recursive search for .gguf files
        for (const auto& entry : std::filesystem::recursive_directory_iterator(scan_dir)) {
            if (entry.is_regular_file() && entry.path().extension() == ".gguf") {
                ModelInfo info;
                info.id = entry.path().stem().string();
                info.name = entry.path().filename().string();
                info.path = entry.path().string();
                info.size = entry.file_size();
                models.push_back(info);
                std::cout << "[LlamaEngine] Found model: " << info.name 
                          << " (" << (info.size / 1024 / 1024) << " MB)" << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "[LlamaEngine] Error scanning models: " << e.what() << std::endl;
    }

    std::sort(models.begin(), models.end(), 
              [](const ModelInfo& a, const ModelInfo& b) { return a.name < b.name; });

    std::cout << "[LlamaEngine] Total models found: " << models.size() << std::endl;

    return models;
}

} // namespace ZeroAI
