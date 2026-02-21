#include "../include/core/config/ConfigManager.h"
#include <fstream>
#include <iostream>

namespace ZeroAI {

ConfigManager& ConfigManager::GetInstance() {
    static ConfigManager instance;
    return instance;
}

bool ConfigManager::LoadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            config_[key] = value;
        }
    }
    
    return true;
}

bool ConfigManager::SaveToFile(const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }
    
    for (const auto& kv : config_) {
        file << kv.first << "=" << kv.second << std::endl;
    }
    
    return true;
}

std::string ConfigManager::GetString(const std::string& key, const std::string& default_value) {
    auto it = config_.find(key);
    return it != config_.end() ? it->second : default_value;
}

int ConfigManager::GetInt(const std::string& key, int default_value) {
    auto it = config_.find(key);
    return it != config_.end() ? std::stoi(it->second) : default_value;
}

double ConfigManager::GetDouble(const std::string& key, double default_value) {
    auto it = config_.find(key);
    return it != config_.end() ? std::stod(it->second) : default_value;
}

bool ConfigManager::GetBool(const std::string& key, bool default_value) {
    auto it = config_.find(key);
    if (it == config_.end()) return default_value;
    return it->second == "true" || it->second == "1";
}

void ConfigManager::SetString(const std::string& key, const std::string& value) {
    config_[key] = value;
}

void ConfigManager::SetInt(const std::string& key, int value) {
    config_[key] = std::to_string(value);
}

void ConfigManager::SetDouble(const std::string& key, double value) {
    config_[key] = std::to_string(value);
}

void ConfigManager::SetBool(const std::string& key, bool value) {
    config_[key] = value ? "true" : "false";
}

} // namespace ZeroAI
