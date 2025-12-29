#!/bin/bash
# Build script for Linux/Render deployment

echo "Building Tic-Tac-Toe server for Linux..."

# Compile with pthread (Linux threads)
g++ -std=c++17 -o tictactoe src/main.cpp -lpthread

if [ $? -eq 0 ]; then
    echo "Build successful!"
    echo "Starting server on port 8080..."
    ./tictactoe
else
    echo "Build failed!"
    exit 1
fi
