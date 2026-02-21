#pragma once
#include <string>

namespace ZeroAI {
struct AppConfig {
    // 模型配置
    std::string model_directory = "D:\\Models";
    std::string default_model;
    int context_length = 4096;
    int gpu_layers = 0;
    int threads = 4;

    // 飞书配置
    std::string feishu_app_id = "cli_a904236de4b85cb3";
    std::string feishu_app_secret = "Ntg35C9ae8WUGG7c6ogUycl2iVemBDpq";
    bool feishu_enabled = true;

    // UI配置
    std::string theme = "dark";
    int font_size = 14;
};

class ConfigManager {
public:
    bool Load(const std::string& path);
    bool Save(const std::string& path);
    AppConfig& GetConfig() { return config_; }
    void SetConfig(const AppConfig& config) { config_ = config; }

private:
    AppConfig config_;
};
} // namespace ZeroAI
