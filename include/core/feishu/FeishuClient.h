#pragma once
#include <string>
#include <functional>

namespace ZeroAI {

class FeishuClient {
public:
    FeishuClient();
    ~FeishuClient();

    bool Connect(const std::string& app_id, const std::string& app_secret);
    void Disconnect();
    bool IsConnected() const;
    bool SendMessage(const std::string& chat_id, const std::string& message);

    using MessageCallback = std::function<void(const std::string& sender, const std::string& message)>;
    void SetMessageCallback(MessageCallback callback);

private:
    bool connected_ = false;
    MessageCallback message_callback_;
};

} // namespace ZeroAI
