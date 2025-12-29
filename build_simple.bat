@echo off
REM Simple build without CMake - for Windows with MSVC or MinGW

echo.
echo ====================================
echo  Tic-Tac-Toe - Simple Build
echo ====================================
echo.

if not exist "bin" mkdir bin

REM Try with MSVC first
where cl.exe >nul 2>nul
if %errorlevel% equ 0 (
    echo Found MSVC compiler, building...
    cl.exe /std:c++17 /Fe:bin\tictactoe.exe src\main.cpp /link ws2_32.lib
    if %errorlevel% equ 0 (
        echo.
        echo Build successful!
        echo.
        echo Run: bin\tictactoe.exe
        pause
        exit /b 0
    )
)

REM Try with MinGW
where g++.exe >nul 2>nul
if %errorlevel% equ 0 (
    echo Found MinGW compiler, building...
    g++.exe -std=c++17 -o bin\tictactoe.exe src\main.cpp -lws2_32
    if %errorlevel% equ 0 (
        echo.
        echo Build successful!
        echo.
        echo Run: bin\tictactoe.exe
        pause
        exit /b 0
    )
)

echo.
echo ERROR: No C++ compiler found!
echo.
echo Please install one of:
echo 1. Visual Studio Community (with C++ tools)
echo    https://visualstudio.microsoft.com/vs/community/
echo.
echo 2. MinGW-w64
echo    https://www.mingw-w64.org/
echo.
echo 3. Or install CMake from: https://cmake.org/download/
echo.
pause
exit /b 1
