#include "../include/app/Application.h"
#include <iostream>

namespace ZeroAI {

Application* Application::instance_ = nullptr;

Application::Application() {
    instance_ = this;
}

Application::~Application() {
    Shutdown();
    instance_ = nullptr;
}

Application* Application::GetInstance() {
    return instance_;
}

bool Application::Initialize(HINSTANCE hInstance, int nCmdShow) {
    std::cout << "[Application] Initializing..." << std::endl;
    
    hinstance_ = hInstance;
    
    llama_engine_ = std::make_unique<LlamaEngine>();
    if (!llama_engine_->Initialize()) {
        std::cerr << "[Application] Failed to initialize LlamaEngine" << std::endl;
        return false;
    }
    std::cout << "[Application] LlamaEngine initialized" << std::endl;
    
    browser_ = std::make_unique<ZeroAIBrowser>();
    
    std::string url = "file:///D:/ZeroAI-Project/resources/index.html";
    
    if (!browser_->Initialize(hInstance, nCmdShow, url)) {
        std::cerr << "[Application] Failed to initialize browser" << std::endl;
        return false;
    }
    std::cout << "[Application] Browser initialized" << std::endl;
    
    initialized_ = true;
    std::cout << "[Application] Initialization complete" << std::endl;
    return true;
}

void Application::Run() {
    if (!initialized_) {
        std::cerr << "[Application] Not initialized" << std::endl;
        return;
    }
    
    running_ = true;
    std::cout << "[Application] Running..." << std::endl;
    
    browser_->RunMessageLoop();
    
    running_ = false;
}

void Application::Shutdown() {
    if (!initialized_) {
        return;
    }
    
    std::cout << "[Application] Shutting down..." << std::endl;
    
    running_ = false;
    
    if (browser_) {
        browser_->Shutdown();
        browser_.reset();
    }
    
    if (llama_engine_) {
        llama_engine_->Shutdown();
        llama_engine_.reset();
    }
    
    initialized_ = false;
    std::cout << "[Application] Shutdown complete" << std::endl;
}

} // namespace ZeroAI
