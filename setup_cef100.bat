@echo off
echo ===========================================
echo    Setup CEF 100
echo ===========================================
cd /d D:\ZeroAI-Project\third_party

:: Backup current
echo Backing up current CEF...
if exist cef_backup_138 rmdir /s /q cef_backup_138
if exist cef_backup_109 rmdir /s /q cef_backup_109
rename cef cef_backup_current

:: Activate CEF 100
echo Activating CEF 100...
rename cef_100 cef

echo.
echo ✅ CEF 100 is now active!
echo Please recompile the test programs:
echo   cd D:\ZeroAI-Project\third_party\cef
echo   cmake -B build -S .
echo   cmake --build build --config Release --target cefsimple
echo.
pause
