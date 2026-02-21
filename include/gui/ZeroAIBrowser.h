#pragma once
#include "cef_browser.h"
#include "CefHandler.h"
#include <string>

namespace ZeroAI {

class ZeroAIBrowser {
public:
    ZeroAIBrowser();
    ~ZeroAIBrowser();

    bool Initialize(HINSTANCE hInstance, int nCmdShow, const std::string& url);
    void RunMessageLoop();
    void Shutdown();
    
    CefRefPtr<CefHandler> GetHandler() const { return handler_; }
    bool IsReady() const { return browser_ready_; }

private:
    bool CreateBrowserWindow(HINSTANCE hInstance, int nCmdShow, const std::string& url);
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    
    CefRefPtr<CefHandler> handler_;
    HWND hwnd_ = nullptr;
    HINSTANCE hinstance_ = nullptr;
    bool browser_ready_ = false;
    int window_width_ = 1280;
    int window_height_ = 900;
    std::string window_title_ = "ZeroAI - Local LLM";
};

} // namespace ZeroAI
