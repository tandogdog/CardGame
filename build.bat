@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ========================================
echo  CardGame Build Script for cocos2d-x 3.17
echo ========================================
echo.

set "BUILD_DIR=%~dp0build"
set "PROJECT_DIR=%~dp0"
set "PROJECT_DIR=%PROJECT_DIR:~0,-1%"

if "%COCOS2DX_ROOT%"=="" (
    set "COCOS_ROOT=D:\Program Files\cocos2d-x-3.17"
) else (
    set "COCOS_ROOT=%COCOS2DX_ROOT%"
)

echo COCOS_ROOT=%COCOS_ROOT%
echo PROJECT_DIR=%PROJECT_DIR%

echo [1/3] Creating build directory...
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

echo [2/3] Running CMake configuration...
cd /d "%BUILD_DIR%"

cmake "%PROJECT_DIR%" -DCOCOS2DX_ROOT="%COCOS_ROOT%" -DCMAKE_BUILD_TYPE=Release -G "Visual Studio 16 2019" -A Win32

if errorlevel 1 (
    echo.
    echo CMake FAILED!
    pause
    exit /b 1
)

echo [3/3] Building project...
cmake --build . --config Release --parallel

if errorlevel 1 (
    echo.
    echo Build FAILED!
    pause
    exit /b 1
)

echo.
echo ========================================
echo  Build SUCCESS!
echo  Executable: %BUILD_DIR%\Release\CardGame.exe
echo ========================================
pause
