#include "../include/gui/CefApp.h"
#include <iostream>

namespace ZeroAI {

CefAppZeroAI::CefAppZeroAI() {
    std::cout << "[CefApp] Created" << std::endl;
}

void CefAppZeroAI::OnBeforeCommandLineProcessing(
    const CefString& process_type,
    CefRefPtr<CefCommandLine> command_line) {
    
    // Enable GPU acceleration
    command_line->AppendSwitch("enable-gpu");
    command_line->AppendSwitch("enable-webgl");
    
    // Enable remote debugging
    command_line->AppendSwitchWithValue("remote-debugging-port", "9222");
    
    std::cout << "[CefApp] Command line processing complete" << std::endl;
}

void CefAppZeroAI::OnContextInitialized() {
    std::cout << "[CefApp] Context initialized" << std::endl;
}

} // namespace ZeroAI
