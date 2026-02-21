#pragma once
#include "cef_client.h"
#include "wrapper/cef_message_router.h"
#include <functional>
#include <string>

namespace ZeroAI {

using JSMessageCallback = std::function<CefRefPtr<CefValue>(const std::string& message, const std::string& args)>;

class CefHandler : public CefClient,
                   public CefDisplayHandler,
                   public CefLifeSpanHandler,
                   public CefLoadHandler {
public:
    CefHandler();
    ~CefHandler();

    CefRefPtr<CefDisplayHandler> GetDisplayHandler() override { return this; }
    CefRefPtr<CefLifeSpanHandler> GetLifeSpanHandler() override { return this; }
    CefRefPtr<CefLoadHandler> GetLoadHandler() override { return this; }
    
    bool OnProcessMessageReceived(CefRefPtr<CefBrowser> browser,
                                  CefRefPtr<CefFrame> frame,
                                  CefProcessId source_process,
                                  CefRefPtr<CefProcessMessage> message) override;

    void OnTitleChange(CefRefPtr<CefBrowser> browser, const CefString& title) override;

    void OnAfterCreated(CefRefPtr<CefBrowser> browser) override;
    bool DoClose(CefRefPtr<CefBrowser> browser) override;
    void OnBeforeClose(CefRefPtr<CefBrowser> browser) override;

    void OnLoadStart(CefRefPtr<CefBrowser> browser, CefRefPtr<CefFrame> frame,
                     TransitionType transition_type) override;
    void OnLoadEnd(CefRefPtr<CefBrowser> browser, CefRefPtr<CefFrame> frame,
                   int httpStatusCode) override;
    void OnLoadError(CefRefPtr<CefBrowser> browser, CefRefPtr<CefFrame> frame,
                     ErrorCode errorCode, const CefString& errorText,
                     const CefString& failedUrl) override;

    CefRefPtr<CefBrowser> GetBrowser() const { return browser_; }
    bool IsClosing() const { return is_closing_; }
    void CloseBrowser(bool force_close);

    void SetJSMessageCallback(JSMessageCallback callback) { js_callback_ = callback; }
    void ExecuteJS(const std::string& js_code);

    CefRefPtr<CefMessageRouterBrowserSide> GetMessageRouter() const { return message_router_; }

private:
    CefRefPtr<CefBrowser> browser_;
    CefRefPtr<CefMessageRouterBrowserSide> message_router_;
    bool is_closing_ = false;
    JSMessageCallback js_callback_;

    IMPLEMENT_REFCOUNTING(CefHandler);
    DISALLOW_COPY_AND_ASSIGN(CefHandler);
};

} // namespace ZeroAI
