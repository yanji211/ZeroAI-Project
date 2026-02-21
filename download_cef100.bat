@echo off
echo ===========================================
echo    CEF 100 Stable Version Downloader
echo ===========================================
echo CEF 100 is more stable and compatible with VS 2019/2022
echo.
echo Press any key to download CEF 100...
pause >nul

:: Download CEF 100.0.24 (stable version)
start https://cef-builds.spotifycdn.com/cef_binary_100.0.24%%2Bg0783cf1%%2Bchromium-100.0.4896.127_windows64.tar.bz2

echo.
echo Download started in your browser.
echo After download completes:
echo 1. Extract to D:\ZeroAI-Project\third_party\cef_100
-echo 2. Run setup_cef100.bat to replace current CEF
echo.
pause
