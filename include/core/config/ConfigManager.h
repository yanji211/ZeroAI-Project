#pragma once
#include <string>
#include <map>

namespace ZeroAI {

class ConfigManager {
public:
    static ConfigManager& GetInstance();

    bool LoadFromFile(const std::string& path);
    bool SaveToFile(const std::string& path);

    std::string GetString(const std::string& key, const std::string& default_value = "");
    int GetInt(const std::string& key, int default_value = 0);
    double GetDouble(const std::string& key, double default_value = 0.0);
    bool GetBool(const std::string& key, bool default_value = false);

    void SetString(const std::string& key, const std::string& value);
    void SetInt(const std::string& key, int value);
    void SetDouble(const std::string& key, double value);
    void SetBool(const std::string& key, bool value);

private:
    ConfigManager() = default;
    std::map<std::string, std::string> config_;
};

} // namespace ZeroAI
