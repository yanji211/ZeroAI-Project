#include "../include/gui/CefV8Handler.h"
#include <iostream>

namespace ZeroAI {

CefV8Handler::CefV8Handler() {
    std::cout << "[CefV8Handler] Created" << std::endl;
}

void CefV8Handler::RegisterFunction(const std::string& name, 
                                    std::function<CefRefPtr<CefV8Value>(const CefV8ValueList& args)> handler) {
    handlers_[name] = handler;
    std::cout << "[CefV8Handler] Registered function: " << name << std::endl;
}

bool CefV8Handler::Execute(const CefString& name, CefRefPtr<CefV8Value> object,
                           const CefV8ValueList& arguments, CefRefPtr<CefV8Value>& retval,
                           CefString& exception) {
    std::string func_name = name.ToString();
    std::cout << "[CefV8Handler] Execute: " << func_name << std::endl;
    
    auto it = handlers_.find(func_name);
    if (it != handlers_.end()) {
        try {
            retval = it->second(arguments);
            return true;
        } catch (const std::exception& e) {
            exception = e.what();
            return false;
        }
    }
    
    exception = "Unknown function: " + func_name;
    return false;
}

} // namespace ZeroAI
