#include "../include/gui/ZeroAIBrowser.h"
#include "../include/gui/CefApp.h"
#include <iostream>
#include <windows.h>

namespace ZeroAI {

static ZeroAIBrowser* g_browser_instance = nullptr;

ZeroAIBrowser::ZeroAIBrowser() {
    g_browser_instance = this;
}

ZeroAIBrowser::~ZeroAIBrowser() {
    Shutdown();
    g_browser_instance = nullptr;
}

bool ZeroAIBrowser::Initialize(HINSTANCE hInstance, int nCmdShow, const std::string& url) {
    std::cout << "[ZeroAIBrowser] Initializing..." << std::endl;
    
    hinstance_ = hInstance;
    
    CefSettings settings;
    settings.no_sandbox = false;
    settings.multi_threaded_message_loop = false;
    settings.external_message_pump = false;
    settings.windowless_rendering_enabled = false;
    
    CefString(&settings.cache_path) = "D:/ZeroAI-Project/cache";
    CefString(&settings.root_cache_path) = "D:/ZeroAI-Project/cache";
    CefString(&settings.locale) = "zh-CN";
    CefString(&settings.log_file) = "D:/ZeroAI-Project/logs/cef.log";
    settings.log_severity = LOGSEVERITY_INFO;
    
    CefMainArgs main_args(hInstance);
    CefRefPtr<CefApp> app(new CefAppZeroAI());
    
    if (!CefInitialize(main_args, settings, app, nullptr)) {
        std::cerr << "[ZeroAIBrowser] Failed to initialize CEF" << std::endl;
        return false;
    }
    
    if (!CreateBrowserWindow(hInstance, nCmdShow, url)) {
        std::cerr << "[ZeroAIBrowser] Failed to create browser window" << std::endl;
        CefShutdown();
        return false;
    }
    
    std::cout << "[ZeroAIBrowser] Initialization complete" << std::endl;
    return true;
}

bool ZeroAIBrowser::CreateBrowserWindow(HINSTANCE hInstance, int nCmdShow, const std::string& url) {
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"ZeroAIBrowserWindow";
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    
    if (!RegisterClassEx(&wc)) {
        std::cerr << "[ZeroAIBrowser] Failed to register window class" << std::endl;
        return false;
    }
    
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int x = (screenWidth - window_width_) / 2;
    int y = (screenHeight - window_height_) / 2;
    
    hwnd_ = CreateWindowExW(
        0,
        L"ZeroAIBrowserWindow",
        std::wstring(window_title_.begin(), window_title_.end()).c_str(),
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        x, y, window_width_, window_height_,
        nullptr, nullptr, hInstance, nullptr
    );
    
    if (!hwnd_) {
        std::cerr << "[ZeroAIBrowser] Failed to create window" << std::endl;
        return false;
    }
    
    ShowWindow(hwnd_, nCmdShow);
    UpdateWindow(hwnd_);
    
    CefWindowInfo window_info;
    window_info.SetAsPopup(nullptr, "ZeroAI");
    RECT rect;
    GetClientRect(hwnd_, &rect);
    window_info.SetAsChild(hwnd_, CefRect(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top));
    
    CefBrowserSettings browser_settings;
    browser_settings.windowless_frame_rate = 60;
    CefString(&browser_settings.default_encoding) = "UTF-8";
    
    handler_ = new CefHandler();
    
    CefBrowserHost::CreateBrowser(window_info, handler_, url, browser_settings, nullptr, nullptr);
    
    browser_ready_ = true;
    std::cout << "[ZeroAIBrowser] Browser window created" << std::endl;
    return true;
}

void ZeroAIBrowser::RunMessageLoop() {
    MSG msg;
    
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
        CefDoMessageLoopWork();
    }
}

void ZeroAIBrowser::Shutdown() {
    if (!browser_ready_) {
        return;
    }
    
    std::cout << "[ZeroAIBrowser] Shutting down..." << std::endl;
    
    if (handler_) {
        handler_->CloseBrowser(true);
        handler_ = nullptr;
    }
    
    CefShutdown();
    
    browser_ready_ = false;
    std::cout << "[ZeroAIBrowser] Shutdown complete" << std::endl;
}

LRESULT CALLBACK ZeroAIBrowser::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE: {
            if (g_browser_instance && g_browser_instance->handler_) {
                CefRefPtr<CefBrowser> browser = g_browser_instance->handler_->GetBrowser();
                if (browser) {
                    HWND browser_hwnd = browser->GetHost()->GetWindowHandle();
                    if (browser_hwnd) {
                        RECT rect;
                        GetClientRect(hwnd, &rect);
                        SetWindowPos(browser_hwnd, nullptr, 
                                     rect.left, rect.top, 
                                     rect.right - rect.left, rect.bottom - rect.top,
                                     SWP_NOZORDER);
                    }
                }
            }
            return DefWindowProc(hwnd, msg, wParam, lParam);
        }
        
        case WM_CLOSE:
            if (g_browser_instance && g_browser_instance->handler_ && 
                !g_browser_instance->handler_->IsClosing()) {
                CefRefPtr<CefBrowser> browser = g_browser_instance->handler_->GetBrowser();
                if (browser) {
                    browser->GetHost()->CloseBrowser(false);
                    return 0;
                }
            }
            break;
            
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

} // namespace ZeroAI
