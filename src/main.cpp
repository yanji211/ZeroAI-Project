#include <windows.h>
#include <iostream>
#include "app/Application.h"

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    
    AllocConsole();
    FILE* dummy;
    freopen_s(&dummy, "CONOUT$", "w", stdout);
    freopen_s(&dummy, "CONOUT$", "w", stderr);
    
    std::cout << "========================================" << std::endl;
    std::cout << "  ZeroAI v1.0.0 - Local LLM Engine" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    ZeroAI::Application app;
    
    if (!app.Initialize(hInstance, nCmdShow)) {
        std::cerr << "[Main] Failed to initialize application" << std::endl;
        MessageBoxW(nullptr, L"Application initialization failed", L"ZeroAI", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    std::cout << "[Main] Application initialized, starting main loop..." << std::endl;
    
    app.Run();
    
    std::cout << "[Main] Application exiting..." << std::endl;
    
    app.Shutdown();
    
    FreeConsole();
    return 0;
}
