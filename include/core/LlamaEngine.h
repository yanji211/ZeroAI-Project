#pragma once
#include <string>
#include <vector>
#include <functional>
#include <memory>

// Forward declaration for llama.cpp types
struct llama_model;
struct llama_context;

namespace ZeroAI {

struct ModelInfo {
    std::string id;
    std::string name;
    std::string path;
    int64_t size = 0;
    int n_params = 0;
};

struct GenerationParams {
    int max_tokens = 512;
    float temperature = 0.7f;
    float top_p = 0.9f;
    float top_k = 40.0f;
    float repeat_penalty = 1.1f;
    int repeat_last_n = 64;
};

using GenerationCallback = std::function<void(const std::string& token, bool is_end)>;

class LlamaEngine {
public:
    LlamaEngine();
    ~LlamaEngine();

    // Prevent copying
    LlamaEngine(const LlamaEngine&) = delete;
    LlamaEngine& operator=(const LlamaEngine&) = delete;

    bool Initialize();
    void Shutdown();

    // Model management
    bool LoadModel(const std::string& model_path);
    void UnloadModel();
    bool IsModelLoaded() const;
    std::string GetLoadedModelName() const;

    // Generation
    std::string Generate(const std::string& prompt, const GenerationParams& params);
    void GenerateAsync(const std::string& prompt, const GenerationParams& params, GenerationCallback callback);
    void StopGeneration();
    bool IsGenerating() const;

    // Model scanning
    std::vector<ModelInfo> ScanModels(const std::string& directory);
    static std::vector<ModelInfo> GetAvailableModels(const std::string& models_dir);

private:
    llama_model* model_ = nullptr;
    llama_context* ctx_ = nullptr;
    bool initialized_ = false;
    bool is_generating_ = false;
    bool stop_requested_ = false;
    std::string loaded_model_path_;
    
    // Model parameters (loaded from model)
    int n_ctx_ = 4096;
    int n_vocab_ = 0;
    int n_embd_ = 0;
};

} // namespace ZeroAI
