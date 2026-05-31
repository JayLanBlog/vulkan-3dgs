@echo off
echo ==========================================
echo Vulkan RT Renderer Build Script
echo ==========================================

set BUILD_DIR=build

:: Clean old build
echo [1/4] Cleaning old build...
if exist "%BUILD_DIR%" rmdir /s /q "%BUILD_DIR%"
mkdir "%BUILD_DIR%"

:: Run CMake
echo [2/4] Running CMake...
cmake -B build -S . -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo CMake failed!
    exit /b 1
)

:: Build project
echo [3/4] Building project...
cmake --build build --config Release
if errorlevel 1 (
    echo Build failed!
    exit /b 1
)

echo [4/4] Build complete!
echo Executable: build\Release\vulkan_rt_renderer.exe
