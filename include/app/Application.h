#pragma once
#include "../core/llama/LlamaEngine.h"
#include "../gui/ZeroAIBrowser.h"
#include <memory>
#include <string>

namespace ZeroAI {

class Application {
public:
    Application();
    ~Application();

    bool Initialize(HINSTANCE hInstance, int nCmdShow);
    void Run();
    void Shutdown();
    
    static Application* GetInstance();
    
    LlamaEngine* GetLlamaEngine() const { return llama_engine_.get(); }
    ZeroAIBrowser* GetBrowser() const { return browser_.get(); }

private:
    static Application* instance_;
    std::unique_ptr<LlamaEngine> llama_engine_;
    std::unique_ptr<ZeroAIBrowser> browser_;
    HINSTANCE hinstance_ = nullptr;
    bool initialized_ = false;
    bool running_ = false;
};

} // namespace ZeroAI
