#include "../include/core/llama/LlamaService.h"
#include <iostream>

namespace ZeroAI {

LlamaService::LlamaService() {
    std::cout << "[LlamaService] Created" << std::endl;
}

LlamaService::~LlamaService() {
    Shutdown();
}

bool LlamaService::Initialize() {
    std::cout << "[LlamaService] Initialized" << std::endl;
    initialized_ = true;
    return true;
}

void LlamaService::Shutdown() {
    initialized_ = false;
    std::cout << "[LlamaService] Shutdown" << std::endl;
}

void LlamaService::ChatCompletion(const std::string& message, StreamCallback callback) {
    if (callback) {
        callback("[Streaming response]", true);
    }
}

std::string LlamaService::Complete(const std::string& message) {
    return "[LlamaService Response] " + message;
}

void LlamaService::SetSystemPrompt(const std::string& prompt) {
    system_prompt_ = prompt;
}

bool LlamaService::IsReady() const {
    return initialized_;
}

} // namespace ZeroAI
