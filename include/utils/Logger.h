#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <ctime>

namespace ZeroAI {

class Logger {
public:
    enum Level {
        DEBUG,
        INFO,
        WARNING,
        ERROR
    };

    static void Init(const std::string& log_file = "");
    static void Log(Level level, const std::string& message);
    
    static void Debug(const std::string& msg) { Log(DEBUG, msg); }
    static void Info(const std::string& msg) { Log(INFO, msg); }
    static void Warning(const std::string& msg) { Log(WARNING, msg); }
    static void Error(const std::string& msg) { Log(ERROR, msg); }

private:
    static std::ofstream log_stream_;
    static Level min_level_;
    static std::string GetTimestamp();
    static std::string LevelToString(Level level);
};

} // namespace ZeroAI
