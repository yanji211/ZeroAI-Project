#include "../include/utils/Logger.h"

namespace ZeroAI {

std::ofstream Logger::log_stream_;
Logger::Level Logger::min_level_ = INFO;

void Logger::Init(const std::string& log_file) {
    if (!log_file.empty()) {
        log_stream_.open(log_file, std::ios::app);
    }
    min_level_ = INFO;
}

void Logger::Log(Level level, const std::string& message) {
    if (level < min_level_) return;
    
    std::string log_line = "[" + GetTimestamp() + "] [" + LevelToString(level) + "] " + message;
    
    std::cout << log_line << std::endl;
    
    if (log_stream_.is_open()) {
        log_stream_ << log_line << std::endl;
        log_stream_.flush();
    }
}

std::string Logger::GetTimestamp() {
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
    
    char buffer[32];
    sprintf_s(buffer, "%04d-%02d-%02d %02d:%02d:%02d",
        1900 + ltm.tm_year, 1 + ltm.tm_mon, ltm.tm_mday,
        ltm.tm_hour, ltm.tm_min, ltm.tm_sec);
    return buffer;
}

std::string Logger::LevelToString(Level level) {
    switch (level) {
        case DEBUG: return "DEBUG";
        case INFO: return "INFO";
        case WARNING: return "WARN";
        case ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

} // namespace ZeroAI
