@echo off
setlocal
set "APPDIR=%~dp0"
set "APP=%APPDIR%beeswarmtool.exe"

if not exist "%APP%" (
    echo [ERROR] beeswarmtool.exe was not found next to this launcher.
    echo Please EXTRACT ALL files from BeeSwarmTool-Portable.zip into a normal folder first.
    echo (Do not run directly inside the ZIP archive!)
    echo.
    pause
    exit /b 1
)

if /I not "%PROCESSOR_ARCHITECTURE%"=="AMD64" if /I not "%PROCESSOR_ARCHITEW6432%"=="AMD64" (
    echo [ERROR] This tool requires 64-bit Windows 10/11.
    echo.
    pause
    exit /b 1
)

:: Remove Windows "Mark of the Web" (Zone.Identifier) so downloaded DLLs are never blocked.
powershell -NoProfile -ExecutionPolicy Bypass -Command "try { Get-ChildItem -LiteralPath '%APPDIR%' -Recurse -File -ErrorAction SilentlyContinue | Unblock-File -ErrorAction SilentlyContinue } catch {}" >nul 2>&1

pushd "%APPDIR%"
start "Bee Swarm Tool" "%APP%"
popd
exit /b 0

