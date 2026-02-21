#pragma once
#include <string>
#include <functional>

namespace ZeroAI {

class LlamaService {
public:
    LlamaService();
    ~LlamaService();

    bool Initialize();
    void Shutdown();

    using StreamCallback = std::function<void(const std::string& token, bool is_end)>;
    void ChatCompletion(const std::string& message, StreamCallback callback);
    std::string Complete(const std::string& message);
    void SetSystemPrompt(const std::string& prompt);
    bool IsReady() const;

private:
    std::string system_prompt_;
    bool initialized_ = false;
};

} // namespace ZeroAI
