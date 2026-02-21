#pragma once
#include "cef_v8.h"
#include <functional>
#include <map>
#include <string>

namespace ZeroAI {

class CefV8Handler : public CefV8HandlerBase {
public:
    CefV8Handler();
    
    void RegisterFunction(const std::string& name, std::function<CefRefPtr<CefV8Value>(const CefV8ValueList& args)> handler);
    
    bool Execute(const CefString& name, CefRefPtr<CefV8Value> object, 
                 const CefV8ValueList& arguments, CefRefPtr<CefV8Value>& retval, 
                 CefString& exception) override;

private:
    std::map<std::string, std::function<CefRefPtr<CefV8Value>(const CefV8ValueList& args)>> handlers_;

    IMPLEMENT_REFCOUNTING(CefV8Handler);
    DISALLOW_COPY_AND_ASSIGN(CefV8Handler);
};

} // namespace ZeroAI
