#pragma once
#include "cef_app.h"
#include "cef_browser.h"
#include "cef_command_line.h"

namespace ZeroAI {

class CefAppZeroAI : public CefApp, public CefBrowserProcessHandler {
public:
    CefAppZeroAI();

    CefRefPtr<CefBrowserProcessHandler> GetBrowserProcessHandler() override {
        return this;
    }

    void OnBeforeCommandLineProcessing(
        const CefString& process_type,
        CefRefPtr<CefCommandLine> command_line) override;

    void OnContextInitialized() override;

private:
    IMPLEMENT_REFCOUNTING(CefAppZeroAI);
    DISALLOW_COPY_AND_ASSIGN(CefAppZeroAI);
};

} // namespace ZeroAI
