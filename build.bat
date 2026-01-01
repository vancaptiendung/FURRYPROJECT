@echo off
REM 3D Graphics Engine Build Script for Windows

echo ==================================
echo 3D Graphics Engine - Build Script
echo ==================================

REM Check if CMake is installed
cmake --version >nul 2>&1
if errorlevel 1 (
    echo Error: CMake is not installed. Please install CMake first.
    exit /b 1
)

REM Create build directory if it doesn't exist
if not exist "build" (
    echo Creating build directory...
    mkdir build
)

REM Check if external directory exists
if not exist "external" (
    echo Creating external directory...
    mkdir external
)

REM Navigate to build directory
cd build

REM Run CMake
echo Running CMake configuration...
cmake ..

REM Build the project
echo Building project...
cmake --build . --config Release

echo.
echo ==================================
echo Build complete!
echo ==================================
echo.
echo To run the application:
echo   cd build
echo   GameWithAI.exe
echo.
echo Make sure the following directories exist relative to the executable:
echo   - shaders\
echo   - resources\
echo.

pause
