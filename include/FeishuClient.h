#pragma once
#include <string>
#include <functional>

namespace ZeroAI {
struct FeishuMessage {
    std::string message_id;
    std::string chat_id;
    std::string sender_id;
    std::string content;
    int64_t timestamp = 0;
};

class FeishuClient {
public:
    FeishuClient();
    ~FeishuClient();
    bool Connect(const std::string& app_id, const std::string& app_secret);
    void Disconnect();
    bool IsConnected() const;
    bool SendMessage(const std::string& chat_id, const std::string& message);
    void SetMessageCallback(std::function<void(const FeishuMessage&)> callback);
};
} // namespace ZeroAI
