# Tic-Tac-Toe Game

A modern Tic-Tac-Toe game built with:
- **Backend**: C++ (HTTP server using native sockets)
- **Frontend**: HTML5 + JavaScript
- **Styling**: Modern CSS with gradient design

## Features

- 🎮 Two-player Tic-Tac-Toe game
- � **Fully Mobile-Responsive** (works on phones & tablets)
- 👆 **Touch Support** (tap to play on mobile devices)
- 💻 Web-based interface (works on any browser)
- ⚡ Real-time game updates
- 🎨 Beautiful UI with animations
- 🔄 New Game button to reset and play again
- ✅ Win detection (rows, columns, diagonals)
- 🤝 Draw detection
- 📐 Auto-scales for portrait & landscape modes
- ⚡ Optimized performance with smooth animations

## Project Structure

```
Tiktak game/
├── src/
│   └── main.cpp                    # C++ server with embedded HTML/CSS/JavaScript
├── build/                          # Build directory (created during build)
├── CMakeLists.txt                  # CMake configuration
├── build.bat                       # Windows build script (just double-click!)
├── run.bat                         # Windows run script (just double-click!)
├── README.md                       # This file
└── MOBILE_AND_CODE_GUIDE.md        # Where is HTML & JavaScript? See this!
```

## System Requirements

- **Windows**: Visual Studio 2019+ or MinGW with C++17 support
- **Linux/Mac**: GCC or Clang with C++17 support
- **CMake**: Version 3.10 or higher

## Building on Windows (Visual Studio)

### Using CMake and Visual Studio

```bash
cd "e:\Tiktak game"
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
```

### Run the executable
```bash
.\bin\Release\tictactoe.exe
```

## Building on Windows (MinGW)

```bash
cd "e:\Tiktak game"
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
```

### Run the executable
```bash
.\bin\tictactoe.exe
```

## Building on Linux/Mac

```bash
cd ~/Tiktak\ game
mkdir build
cd build
cmake ..
cmake --build .
```

### Run the executable
```bash
./bin/tictactoe
```

## Running the Game

### On Windows (Easiest):

1. **Double-click `build.bat`** (one-time setup)
   - Automatically configures CMake
   - Compiles the C++ server
   
2. **Double-click `run.bat`** (start playing!)
   - Server starts on http://localhost:8080
   - Open your browser
   - Start playing!

### On Linux/Mac:

```bash
cd ~/Tiktak\ game
mkdir build
cd build
cmake ..
cmake --build .
./bin/tictactoe
```

Then open your browser to: `http://localhost:8080`

## How to Play

- **Player X** goes first (automatic)
- **Player O** goes second
- **On Desktop**: Click empty squares with your mouse
- **On Mobile/Tablet**: Tap empty squares with your finger
- First player to get 3 in a row wins
- Click/tap "New Game" to play again

---

## 📱 Mobile & Touch Support

The game is **fully optimized for mobile devices**!

### Features:
- ✅ Works perfectly on iPhone, Android, tablets
- ✅ Touch-responsive (tap to play)
- ✅ Auto-adapts to portrait and landscape
- ✅ Optimized touch targets (44x44px minimum)
- ✅ No lag or zoom delays
- ✅ Responsive fonts and layout

### Play on Your Phone:

1. **Same WiFi Network**: Find your computer's IP address
   - Windows: Open Command Prompt, type `ipconfig`
   - Look for "IPv4 Address" (e.g., `192.168.1.100`)

2. **On Your Phone**: Open browser and go to:
   ```
   http://YOUR_COMPUTER_IP:8080
   ```

3. **Start Playing**: Tap squares to make moves!

**See [MOBILE_AND_CODE_GUIDE.md](MOBILE_AND_CODE_GUIDE.md) for more details!**

## Where Are The HTML & JavaScript Files?

**Good Question!** They are **embedded inside the C++ file**!

### Location:
- **File**: `src/main.cpp`
- **HTML/CSS**: Lines 113-338
- **JavaScript**: Lines 366-485
- **C++ Server**: Lines 501-580

### Why Embedded?
- ✅ Single executable file (no separate assets to manage)
- ✅ Faster deployment
- ✅ Easier to modify (everything in one place)
- ✅ No need for a static file server

### To Edit The Game:
1. Open `src/main.cpp` in any text editor
2. Find the HTML section (search for `<!DOCTYPE html>`)
3. Edit HTML, CSS, or JavaScript
4. Run `build.bat` again to rebuild

**See [MOBILE_AND_CODE_GUIDE.md](MOBILE_AND_CODE_GUIDE.md) for exact line numbers and more info!**

## Technical Details

### C++ Backend
- Uses native sockets (WinSock2 on Windows, BSD sockets on Linux/Mac)
- Multi-threaded server handling multiple connections
- Built-in game logic for win/draw detection
- HTTP server implementation without external dependencies (except libjsoncpp, which can be avoided)

### Frontend
- Pure JavaScript (no frameworks required)
- Client-side game state management
- Real-time UI updates
- Responsive design using CSS Grid

## Architecture

```
Browser (HTML + JS)
        ↓ HTTP
    C++ Server
        ↓
   Game Logic (Win/Draw Detection)
        ↓
    Socket I/O
```

## Troubleshooting

### Port 8080 already in use
If port 8080 is already in use, you can modify the port in `src/main.cpp`:
```cpp
address.sin_port = htons(8081);  // Change 8080 to 8081
```

### CMake not found
Install CMake from https://cmake.org/download/

### Visual Studio build tools not found
- Download Visual Studio Community from https://visualstudio.microsoft.com/
- Ensure C++ desktop development tools are installed

## Future Enhancements

- AI opponent (unbeatable minimax algorithm)
- Game statistics and scorekeeping
- Multiplayer online support
- Mobile app version
- Game replay feature

## License

This project is open source and available for educational purposes.

## Author

Created as a demonstration of C++ backend with web frontend integration.
