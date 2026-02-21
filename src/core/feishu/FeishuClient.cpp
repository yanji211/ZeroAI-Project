#include "../include/core/feishu/FeishuClient.h"
#include <iostream>

namespace ZeroAI {

FeishuClient::FeishuClient() {
    std::cout << "[FeishuClient] Created" << std::endl;
}

FeishuClient::~FeishuClient() {
    Disconnect();
}

bool FeishuClient::Connect(const std::string& app_id, const std::string& app_secret) {
    std::cout << "[FeishuClient] Connecting to Feishu..." << std::endl;
    connected_ = true;
    return true;
}

void FeishuClient::Disconnect() {
    if (connected_) {
        std::cout << "[FeishuClient] Disconnected" << std::endl;
        connected_ = false;
    }
}

bool FeishuClient::IsConnected() const {
    return connected_;
}

bool FeishuClient::SendMessage(const std::string& chat_id, const std::string& message) {
    if (!connected_) return false;
    std::cout << "[FeishuClient] Send to " << chat_id << ": " << message << std::endl;
    return true;
}

void FeishuClient::SetMessageCallback(MessageCallback callback) {
    message_callback_ = callback;
}

} // namespace ZeroAI
