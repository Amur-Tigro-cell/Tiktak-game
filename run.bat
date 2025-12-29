@echo off
REM Tic-Tac-Toe Run Script for Windows

echo.
echo ====================================
echo  Tic-Tac-Toe Game - Server
echo ====================================
echo.

if not exist "build\bin\Release\tictactoe.exe" (
    if not exist "build\bin\tictactoe.exe" (
        echo.
        echo ERROR: Executable not found!
        echo Please build the project first by running: build.bat
        echo.
        pause
        exit /b 1
    )
    set EXE=build\bin\tictactoe.exe
) else (
    set EXE=build\bin\Release\tictactoe.exe
)

echo.
echo Starting Tic-Tac-Toe server...
echo.

%EXE%

pause
