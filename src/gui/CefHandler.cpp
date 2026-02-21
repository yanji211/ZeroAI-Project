#include "../include/gui/CefHandler.h"
#include <iostream>
#include <sstream>
#include <windows.h>

namespace ZeroAI {

CefHandler::CefHandler() {
    std::cout << "[CefHandler] Created" << std::endl;
    
    CefMessageRouterConfig config;
    message_router_ = CefMessageRouterBrowserSide::Create(config);
}

CefHandler::~CefHandler() {
    std::cout << "[CefHandler] Destroyed" << std::endl;
}

bool CefHandler::OnProcessMessageReceived(CefRefPtr<CefBrowser> browser,
                                          CefRefPtr<CefFrame> frame,
                                          CefProcessId source_process,
                                          CefRefPtr<CefProcessMessage> message) {
    if (message_router_->OnProcessMessageReceived(browser, frame, source_process, message)) {
        return true;
    }
    return false;
}

void CefHandler::OnTitleChange(CefRefPtr<CefBrowser> browser, const CefString& title) {
    std::wstring title_wstr = title.ToWString();
    std::wcout << L"[CefHandler] Title changed: " << title_wstr << std::endl;
    
    HWND hwnd = browser->GetHost()->GetWindowHandle();
    if (hwnd) {
        SetWindowTextW(hwnd, title_wstr.c_str());
    }
}

void CefHandler::OnAfterCreated(CefRefPtr<CefBrowser> browser) {
    std::cout << "[CefHandler] Browser created" << std::endl;
    browser_ = browser;
}

bool CefHandler::DoClose(CefRefPtr<CefBrowser> browser) {
    std::cout << "[CefHandler] DoClose called" << std::endl;
    if (browser->GetIdentifier() == browser_->GetIdentifier()) {
        is_closing_ = true;
    }
    return false;
}

void CefHandler::OnBeforeClose(CefRefPtr<CefBrowser> browser) {
    std::cout << "[CefHandler] Browser closing" << std::endl;
    if (browser->GetIdentifier() == browser_->GetIdentifier()) {
        browser_ = nullptr;
        message_router_ = nullptr;
    }
}

void CefHandler::OnLoadStart(CefRefPtr<CefBrowser> browser, CefRefPtr<CefFrame> frame,
                             TransitionType transition_type) {
    if (frame->IsMain()) {
        std::cout << "[CefHandler] Page load started" << std::endl;
    }
}

void CefHandler::OnLoadEnd(CefRefPtr<CefBrowser> browser, CefRefPtr<CefFrame> frame,
                           int httpStatusCode) {
    if (frame->IsMain()) {
        std::cout << "[CefHandler] Page load complete (HTTP " << httpStatusCode << ")" << std::endl;
        
        // Inject JavaScript API
        std::string init_js = R"(
            window.zeroAI = window.zeroAI || {};
            
            window.zeroAI.sendMessage = function(message, args) {
                return new Promise((resolve, reject) => {
                    if (window.cefQuery) {
                        window.cefQuery({
                            request: JSON.stringify({ message: message, args: args }),
                            onSuccess: resolve,
                            onFailure: reject
                        });
                    } else {
                        reject(new Error('CEF bridge not available'));
                    }
                });
            };
            
            window.zeroAI.onEvent = function(eventName, callback) {
                window.addEventListener('zeroAI-' + eventName, function(e) {
                    callback(e.detail);
                });
            };
            
            console.log('[ZeroAI] JavaScript API initialized');
        )";
        
        frame->ExecuteJavaScript(init_js, frame->GetURL(), 0);
    }
}

void CefHandler::OnLoadError(CefRefPtr<CefBrowser> browser, CefRefPtr<CefFrame> frame,
                             ErrorCode errorCode, const CefString& errorText,
                             const CefString& failedUrl) {
    std::cerr << "[CefHandler] Load error: " << errorCode 
              << " - " << errorText.ToString() 
              << " (" << failedUrl.ToString() << ")" << std::endl;
    
    if (errorCode != ERR_ABORTED) {
        std::stringstream ss;
        ss << "<html><body style='background:#1a1a2e;color:#eee;font-family:sans-serif;padding:40px;'>"
           << "<h1>Load Error</h1>"
           << "<p>Failed to load: " << failedUrl.ToString() << "</p>"
           << "<p>Error: " << errorText.ToString() << "</p>"
           << "</body></html>";
        frame->LoadURL("data:text/html," + ss.str());
    }
}

void CefHandler::CloseBrowser(bool force_close) {
    if (browser_) {
        browser_->GetHost()->CloseBrowser(force_close);
    }
}

void CefHandler::ExecuteJS(const std::string& js_code) {
    if (browser_ && browser_->GetMainFrame()) {
        browser_->GetMainFrame()->ExecuteJavaScript(js_code, browser_->GetMainFrame()->GetURL(), 0);
    }
}

} // namespace ZeroAI
