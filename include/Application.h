#pragma once
#include <memory>
#include <string>

namespace ZeroAI {
class LlamaService;
class FeishuClient;
class ConfigManager;

class Application {
public:
    Application();
    ~Application();
    static Application* GetInstance();
    bool Initialize();
    void Run();
    void Shutdown();
    LlamaService* GetLlamaService() const;
    FeishuClient* GetFeishuClient() const;
    ConfigManager* GetConfigManager() const;

private:
    static Application* instance_;
    std::unique_ptr<LlamaService> llama_service_;
    std::unique_ptr<FeishuClient> feishu_client_;
    std::unique_ptr<ConfigManager> config_manager_;
    bool initialized_ = false;
    bool running_ = false;
};
} // namespace ZeroAI
