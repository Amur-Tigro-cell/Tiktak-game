@echo off
REM Tic-Tac-Toe Build Script for Windows

echo.
echo ====================================
echo  Tic-Tac-Toe Game - Build Script
echo ====================================
echo.

REM Check if build directory exists
if not exist "build" (
    echo Creating build directory...
    mkdir build
)

cd build

REM Check if CMake is available
where cmake >nul 2>nul
if errorlevel 1 (
    echo.
    echo ERROR: CMake is not installed or not in PATH
    echo Please install CMake from: https://cmake.org/download/
    echo.
    pause
    exit /b 1
)

echo.
echo Configuring CMake...
cmake .. -G "Visual Studio 16 2019"

if errorlevel 1 (
    echo.
    echo ERROR: CMake configuration failed
    echo Try: cmake .. -G "MinGW Makefiles"
    echo Or check your Visual Studio installation
    echo.
    pause
    exit /b 1
)

echo.
echo Building project...
cmake --build . --config Release

if errorlevel 1 (
    echo.
    echo ERROR: Build failed
    echo.
    pause
    exit /b 1
)

echo.
echo ====================================
echo  Build Successful!
echo ====================================
echo.
echo To run the server, execute:
echo   .\bin\Release\tictactoe.exe
echo.
echo Then open your browser and go to:
echo   http://localhost:8080
echo.
pause
