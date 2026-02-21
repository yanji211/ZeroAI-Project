#pragma once
#include <string>
#include <vector>

namespace ZeroAI {
struct ModelInfo {
    std::string id;
    std::string name;
    std::string path;
    int64_t size = 0;
};

struct GenerationParams {
    int max_tokens = 512;
    float temperature = 0.7f;
    float top_p = 0.9f;
};

class LlamaService {
public:
    LlamaService();
    ~LlamaService();
    bool LoadModel(const std::string& model_path);
    void UnloadModel();
    bool IsModelLoaded() const;
    std::string Generate(const std::string& prompt, const GenerationParams& params);
    std::vector<ModelInfo> ScanModels(const std::string& directory);
};
} // namespace ZeroAI
