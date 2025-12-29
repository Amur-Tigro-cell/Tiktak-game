#include <string>
#include <vector>
#include <iostream>
#include <algorithm>
#include <sstream>

// Simple HTTP server for Tic-Tac-Toe game
// We'll use a basic socket-based approach

#ifdef _WIN32
    #include <winsock2.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #define closesocket close
#endif

#include <cstring>
#include <cstdlib>
#include <thread>

class TicTacToe {
private:
    std::vector<int> board;
    int currentPlayer;
    bool gameOver;
    int winner;

public:
    TicTacToe() : board(9, 0), currentPlayer(1), gameOver(false), winner(0) {}

    bool makeMove(int position) {
        if (position < 0 || position >= 9 || board[position] != 0 || gameOver) {
            return false;
        }
        board[position] = currentPlayer;
        checkWinner();
        if (!gameOver) {
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
        return true;
    }

    void checkWinner() {
        // Winning combinations
        int winCombos[8][3] = {
            {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // rows
            {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // columns
            {0, 4, 8}, {2, 4, 6}              // diagonals
        };

        for (int i = 0; i < 8; i++) {
            if (board[winCombos[i][0]] != 0 &&
                board[winCombos[i][0]] == board[winCombos[i][1]] &&
                board[winCombos[i][1]] == board[winCombos[i][2]]) {
                winner = board[winCombos[i][0]];
                gameOver = true;
                return;
            }
        }

        // Check for draw
        bool isBoardFull = true;
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) {
                isBoardFull = false;
                break;
            }
        }
        if (isBoardFull) {
            gameOver = true;
            winner = 0; // draw
        }
    }

    std::string getState() {
        std::stringstream ss;
        ss << "{\"board\":[";
        for (int i = 0; i < 9; i++) {
            ss << board[i];
            if (i < 8) ss << ",";
        }
        ss << "],\"currentPlayer\":" << currentPlayer 
           << ",\"gameOver\":" << (gameOver ? "true" : "false")
           << ",\"winner\":" << winner << "}";
        return ss.str();
    }

    void reset() {
        board.assign(9, 0);
        currentPlayer = 1;
        gameOver = false;
        winner = 0;
    }

    bool isBoardFull() {
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) return false;
        }
        return true;
    }
};

// Global game instance
TicTacToe game;

std::string getHTMLContent() {
    return R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no, viewport-fit=cover">
    <meta name="theme-color" content="#667eea">
    <meta name="apple-mobile-web-app-capable" content="yes">
    <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
    <title>Tic-Tac-Toe Game</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
            -webkit-touch-callout: none;
            -webkit-user-select: none;
            user-select: none;
        }
        
        html, body {
            width: 100%;
            height: 100%;
            overflow: hidden;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            display: flex;
            justify-content: center;
            align-items: center;
            padding: 10px;
            min-height: 100vh;
        }
        
        .container {
            background: white;
            border-radius: 20px;
            box-shadow: 0 20px 60px rgba(0, 0, 0, 0.3);
            padding: 20px;
            max-width: 500px;
            width: 100%;
            max-height: 90vh;
            display: flex;
            flex-direction: column;
        }
        
        h1 {
            text-align: center;
            color: #333;
            margin-bottom: 5px;
            font-size: clamp(1.8em, 5vw, 2.5em);
            white-space: nowrap;
        }
        
        .status {
            text-align: center;
            color: #666;
            font-size: clamp(1em, 4vw, 1.2em);
            margin-bottom: 15px;
            height: auto;
            min-height: 30px;
            display: flex;
            align-items: center;
            justify-content: center;
        }
        
        .status.x {
            color: #667eea;
        }
        
        .status.o {
            color: #764ba2;
        }
        
        .status.winner {
            color: #27ae60;
            font-weight: bold;
            animation: pulse 0.5s;
        }
        
        .status.draw {
            color: #e74c3c;
            font-weight: bold;
        }
        
        @keyframes pulse {
            0%, 100% { transform: scale(1); }
            50% { transform: scale(1.05); }
        }
        
        .board {
            display: grid;
            grid-template-columns: repeat(3, 1fr);
            gap: 8px;
            margin-bottom: 20px;
            background: #f0f0f0;
            padding: 8px;
            border-radius: 10px;
            flex: 1;
            min-height: 0;
        }
        
        .cell {
            width: 100%;
            aspect-ratio: 1;
            background: white;
            border: none;
            border-radius: 8px;
            font-size: clamp(1.5em, 10vw, 2.5em);
            font-weight: bold;
            cursor: pointer;
            transition: all 0.2s ease;
            box-shadow: 0 2px 10px rgba(0, 0, 0, 0.1);
            touch-action: manipulation;
            -webkit-tap-highlight-color: transparent;
            display: flex;
            align-items: center;
            justify-content: center;
            padding: 0;
        }
        
        .cell:hover:not(:disabled) {
            transform: scale(1.03);
            box-shadow: 0 4px 15px rgba(0, 0, 0, 0.2);
        }
        
        .cell:active:not(:disabled) {
            transform: scale(0.95);
        }
        
        .cell:disabled {
            opacity: 0.8;
        }
        
        .cell.x {
            color: #667eea;
        }
        
        .cell.o {
            color: #764ba2;
        }
        
        .controls {
            display: flex;
            gap: 10px;
            justify-content: center;
            flex-wrap: wrap;
        }
        
        button {
            padding: clamp(10px, 3vw, 15px) clamp(15px, 4vw, 25px);
            font-size: clamp(0.9em, 3.5vw, 1.1em);
            font-weight: bold;
            border: none;
            border-radius: 8px;
            cursor: pointer;
            transition: all 0.2s ease;
            touch-action: manipulation;
            -webkit-tap-highlight-color: transparent;
            min-height: 44px;
            min-width: 44px;
        }
        
        .btn-reset {
            background: #667eea;
            color: white;
            flex: 1;
            min-width: 120px;
        }
        
        .btn-reset:hover:not(:disabled) {
            background: #5568d3;
            transform: translateY(-2px);
            box-shadow: 0 5px 15px rgba(102, 126, 234, 0.4);
        }
        
        .btn-reset:active:not(:disabled) {
            transform: translateY(0);
        }
        
        .btn-reset:disabled {
            opacity: 0.6;
        }
        
        .stats {
            text-align: center;
            color: #999;
            font-size: clamp(0.8em, 2.5vw, 0.9em);
            margin-top: 10px;
        }
        
        /* Celebration animations */
        @keyframes bounce {
            0%, 100% { transform: translateY(0) scale(1); }
            50% { transform: translateY(-20px) scale(1.05); }
        }
        
        @keyframes sparkle {
            0% { opacity: 1; transform: scale(1); }
            100% { opacity: 0; transform: scale(0); }
        }
        
        @keyframes confetti-fall {
            to { transform: translateY(500px) rotate(360deg); opacity: 0; }
        }
        
        @keyframes rainbow {
            0% { color: #667eea; }
            25% { color: #ff6b6b; }
            50% { color: #ffd93d; }
            75% { color: #27ae60; }
            100% { color: #667eea; }
        }
        
        @keyframes scaleInBounce {
            0% { transform: scale(0); }
            50% { transform: scale(1.1); }
            100% { transform: scale(1); }
        }
        
        @keyframes trophyBounce {
            0%, 100% { transform: translateY(0) rotate(0deg); }
            25% { transform: translateY(-30px) rotate(-5deg); }
            50% { transform: translateY(-60px) rotate(5deg); }
            75% { transform: translateY(-30px) rotate(-5deg); }
        }
        
        @keyframes starBurst {
            0% { transform: scale(1) rotate(0deg); opacity: 1; }
            100% { transform: scale(0) rotate(360deg); opacity: 0; }
        }
        
        .celebration {
            animation: bounce 0.6s ease-in-out, rainbow 1.5s ease-in-out !important;
            font-weight: bold;
            font-size: 1.3em;
        }
        
        /* Win Modal Styles */
        .win-modal {
            display: none;
            position: fixed;
            top: 0;
            left: 0;
            width: 100%;
            height: 100%;
            background: rgba(0, 0, 0, 0.7);
            z-index: 1000;
            justify-content: center;
            align-items: center;
            backdrop-filter: blur(5px);
        }
        
        .win-modal.show {
            display: flex;
            animation: fadeIn 0.3s ease-in-out;
        }
        
        @keyframes fadeIn {
            from { opacity: 0; }
            to { opacity: 1; }
        }
        
        .win-modal-content {
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            padding: 40px;
            border-radius: 30px;
            text-align: center;
            box-shadow: 0 0 60px rgba(102, 126, 234, 0.6);
            position: relative;
            animation: scaleInBounce 0.5s cubic-bezier(0.34, 1.56, 0.64, 1);
            max-width: 90%;
            width: 400px;
        }
        
        .win-message {
            font-size: clamp(1.5em, 6vw, 3em);
            font-weight: bold;
            color: white;
            margin-bottom: 20px;
            text-shadow: 0 4px 8px rgba(0, 0, 0, 0.3);
            animation: rainbow 2s ease-in-out infinite;
        }
        
        .trophy {
            font-size: 80px;
            margin: 20px 0;
            animation: trophyBounce 1.2s ease-in-out infinite;
            filter: drop-shadow(0 4px 8px rgba(0, 0, 0, 0.3));
        }
        
        .btn-play-again {
            background: white;
            color: #667eea;
            padding: 15px 40px;
            font-size: clamp(1em, 4vw, 1.2em);
            font-weight: bold;
            border: none;
            border-radius: 25px;
            cursor: pointer;
            transition: all 0.3s ease;
            margin-top: 20px;
            min-height: 50px;
        }
        
        .btn-play-again:hover {
            transform: scale(1.1);
            box-shadow: 0 8px 20px rgba(0, 0, 0, 0.3);
        }
        
        .btn-play-again:active {
            transform: scale(0.95);
        }
        
        .confetti {
            position: fixed;
            pointer-events: none;
            width: 10px;
            height: 10px;
            background: #667eea;
            animation: confetti-fall 3s linear forwards;
        }
        
        /* Mobile optimizations */
        @media (max-width: 600px) {
            .container {
                padding: 15px;
                border-radius: 15px;
            }
            
            .board {
                gap: 6px;
                padding: 6px;
            }
            
            .cell {
                border-radius: 6px;
            }
        }
        
        @media (orientation: landscape) {
            body {
                padding: 5px;
            }
            
            .container {
                max-height: 100vh;
                padding: 15px;
            }
            
            h1 {
                margin-bottom: 3px;
                font-size: 1.8em;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>TIC-TAC-TOE</h1>
        <div class="status" id="status">Player X's Turn</div>
        <div class="board" id="board">
            <button class="cell" data-index="0"></button>
            <button class="cell" data-index="1"></button>
            <button class="cell" data-index="2"></button>
            <button class="cell" data-index="3"></button>
            <button class="cell" data-index="4"></button>
            <button class="cell" data-index="5"></button>
            <button class="cell" data-index="6"></button>
            <button class="cell" data-index="7"></button>
            <button class="cell" data-index="8"></button>
        </div>
        <div class="controls">
            <button class="btn-reset" id="newGameBtn">New Game</button>
        </div>
        <div class="stats">
            <p>🎮 Tiktok Games in Screen 🎮</p>
        </div>
    </div>

    <!-- Grand Celebration Modal -->
    <div id="winModal" class="win-modal">
        <div class="win-modal-content">
            <div class="win-message" id="winMessage"></div>
            <div class="trophy">🏆</div>
            <button class="btn-play-again" id="playAgainBtn">Play Again</button>
        </div>
    </div>

    <script>
        const gameState = {
            board: [0, 0, 0, 0, 0, 0, 0, 0, 0],
            currentPlayer: 1,
            gameOver: false,
            winner: null
        };

        const winModal = document.getElementById('winModal');
        const winMessage = document.getElementById('winMessage');
        const playAgainBtn = document.getElementById('playAgainBtn');

        function updateBoard() {
            const cells = document.querySelectorAll('.cell');
            cells.forEach((cell, index) => {
                cell.classList.remove('x', 'o');
                const value = gameState.board[index];
                if (value === 1) {
                    cell.textContent = 'X';
                    cell.classList.add('x');
                } else if (value === 2) {
                    cell.textContent = 'O';
                    cell.classList.add('o');
                } else {
                    cell.textContent = '';
                }
                cell.disabled = value !== 0 || gameState.gameOver;
            });
        }

        function updateStatus() {
            const statusEl = document.getElementById('status');
            if (gameState.gameOver) {
                if (gameState.winner === 0) {
                    const msg = "🤝 It's a Draw! 🤝";
                    statusEl.textContent = msg;
                    statusEl.className = 'status draw';
                    showWinModal(msg);
                } else {
                    const playerName = gameState.winner === 1 ? 'X' : 'O';
                    const msg = `🎉 Player ${playerName} Wins! 🎉`;
                    statusEl.textContent = msg;
                    statusEl.className = 'status winner celebration';
                    createConfetti();
                    showWinModal(msg);
                }
            } else {
                statusEl.textContent = `Player ${gameState.currentPlayer === 1 ? 'X' : 'O'}'s Turn`;
                statusEl.className = `status ${gameState.currentPlayer === 1 ? 'x' : 'o'}`;
            }
        }

        function showWinModal(message) {
            winMessage.textContent = message;
            winModal.classList.add('show');
        }

        function showWinModal(playerName) {
            setTimeout(() => {
                const modal = document.getElementById('winModal');
                const message = document.getElementById('winMessage');
                message.textContent = `🎊 PLAYER ${playerName} WINS! 🎊`;
                modal.classList.add('show');
                createGrandCelebration();
            }, 800);
        }

        function showDrawModal() {
            setTimeout(() => {
                const modal = document.getElementById('winModal');
                const message = document.getElementById('winMessage');
                const trophy = modal.querySelector('.trophy');
                message.textContent = `It's a Draw!`;
                trophy.textContent = '🤝';
                modal.classList.add('show');
            }, 800);
        }

        function createGrandCelebration() {
            // Create more intense confetti
            for (let i = 0; i < 100; i++) {
                setTimeout(() => {
                    createConfettiPiece();
                }, i * 20);
            }
            
            // Create star bursts
            for (let i = 0; i < 8; i++) {
                const star = document.createElement('div');
                star.textContent = '⭐';
                star.style.position = 'fixed';
                star.style.fontSize = '2em';
                star.style.pointerEvents = 'none';
                star.style.left = window.innerWidth / 2 + 'px';
                star.style.top = window.innerHeight / 2 + 'px';
                star.style.animation = `starBurst 1.5s ease-out forwards`;
                star.style.transform = `rotate(${(360 / 8) * i}deg) translateX(100px)`;
                document.body.appendChild(star);
                setTimeout(() => star.remove(), 1500);
            }
        }

        function createConfettiPiece() {
            const colors = ['#667eea', '#764ba2', '#ff6b6b', '#ffd93d', '#27ae60', '#00d4ff', '#ff00ff', '#ffaa00'];
            const confetti = document.createElement('div');
            confetti.className = 'confetti';
            confetti.style.left = Math.random() * 100 + '%';
            confetti.style.top = Math.random() * 100 + '%';
            confetti.style.backgroundColor = colors[Math.floor(Math.random() * colors.length)];
            confetti.style.width = (Math.random() * 12 + 6) + 'px';
            confetti.style.height = confetti.style.width;
            confetti.style.borderRadius = Math.random() > 0.5 ? '50%' : '0';
            confetti.style.animation = `confetti-fall ${Math.random() * 3 + 2}s linear forwards`;
            document.body.appendChild(confetti);
            setTimeout(() => confetti.remove(), 5000);
        }

        function createConfetti() {
            const colors = ['#667eea', '#764ba2', '#ff6b6b', '#ffd93d', '#27ae60', '#00d4ff'];
            const container = document.querySelector('.container');
            
            for (let i = 0; i < 50; i++) {
                setTimeout(() => {
                    const confetti = document.createElement('div');
                    confetti.className = 'confetti';
                    confetti.style.left = Math.random() * 100 + '%';
                    confetti.style.top = '-10px';
                    confetti.style.backgroundColor = colors[Math.floor(Math.random() * colors.length)];
                    confetti.style.width = (Math.random() * 8 + 4) + 'px';
                    confetti.style.height = confetti.style.width;
                    confetti.style.borderRadius = '50%';
                    confetti.style.animation = `confetti-fall ${Math.random() * 2 + 2.5}s linear forwards`;
                    document.body.appendChild(confetti);
                    
                    setTimeout(() => confetti.remove(), 3000);
                }, i * 30);
            }
        }

        function checkWinner() {
            const board = gameState.board;
            const winCombos = [
                [0, 1, 2], [3, 4, 5], [6, 7, 8],
                [0, 3, 6], [1, 4, 7], [2, 5, 8],
                [0, 4, 8], [2, 4, 6]
            ];

            for (let combo of winCombos) {
                if (board[combo[0]] !== 0 &&
                    board[combo[0]] === board[combo[1]] &&
                    board[combo[1]] === board[combo[2]]) {
                    gameState.gameOver = true;
                    gameState.winner = board[combo[0]];
                    return;
                }
            }

            // Check for draw
            if (board.every(cell => cell !== 0)) {
                gameState.gameOver = true;
                gameState.winner = 0;
            }
        }

        function makeMove(index) {
            if (gameState.board[index] !== 0 || gameState.gameOver) return;
            
            gameState.board[index] = gameState.currentPlayer;
            checkWinner();
            
            if (!gameState.gameOver) {
                gameState.currentPlayer = gameState.currentPlayer === 1 ? 2 : 1;
            }
            
            updateBoard();
            updateStatus();
        }

        function resetGame() {
            gameState.board = [0, 0, 0, 0, 0, 0, 0, 0, 0];
            gameState.currentPlayer = 1;
            gameState.gameOver = false;
            gameState.winner = null;
            winModal.classList.remove('show');
            updateBoard();
            updateStatus();
        }

        // Touch and click event handlers
        document.querySelectorAll('.cell').forEach(cell => {
            // Handle mouse clicks
            cell.addEventListener('click', function(e) {
                e.preventDefault();
                const index = parseInt(this.dataset.index);
                makeMove(index);
            });

            // Handle touch events
            cell.addEventListener('touchstart', function(e) {
                e.preventDefault();
                this.style.opacity = '0.7';
            }, false);

            cell.addEventListener('touchend', function(e) {
                e.preventDefault();
                this.style.opacity = '1';
                const index = parseInt(this.dataset.index);
                makeMove(index);
            }, false);

            cell.addEventListener('touchcancel', function(e) {
                e.preventDefault();
                this.style.opacity = '1';
            }, false);
        });

        // New Game button
        document.getElementById('newGameBtn').addEventListener('click', resetGame);
        playAgainBtn.addEventListener('click', resetGame);

        // Play Again button in modal
        document.getElementById('playAgainBtn').addEventListener('click', function() {
            document.getElementById('winModal').classList.remove('show');
            resetGame();
        });

        // Close modal when clicking outside
        document.getElementById('winModal').addEventListener('click', function(e) {
            if (e.target === this) {
                this.classList.remove('show');
                resetGame();
            }
        });

        // Prevent accidental zoom on double-tap
        let lastTouchEnd = 0;
        document.addEventListener('touchend', function(e) {
            const now = Date.now();
            if (now - lastTouchEnd <= 300) {
                e.preventDefault();
            }
            lastTouchEnd = now;
        }, false);

        // Initial render
        updateBoard();
        updateStatus();
    </script>
</body>
</html>
    )";
}

void handleClient(SOCKET clientSocket) {
    char buffer[4096] = {0};
    int valread = recv(clientSocket, buffer, sizeof(buffer), 0);
    
    if (valread > 0) {
        std::string request(buffer);
        std::string response;

        if (request.find("GET / ") != std::string::npos) {
            // Serve HTML
            std::string html = getHTMLContent();
            response = "HTTP/1.1 200 OK\r\n";
            response += "Content-Type: text/html\r\n";
            response += "Content-Length: " + std::to_string(html.length()) + "\r\n";
            response += "Connection: close\r\n\r\n";
            response += html;
        } 
        else if (request.find("POST /move") != std::string::npos) {
            // Parse move request and make move
            size_t bodyStart = request.find("\r\n\r\n");
            if (bodyStart != std::string::npos) {
                std::string body = request.substr(bodyStart + 4);
                // Simple parsing: expecting {"position": number}
                size_t pos = body.find(":");
                if (pos != std::string::npos) {
                    int position = std::stoi(body.substr(pos + 1, 1));
                    game.makeMove(position);
                }
            }
            std::string state = game.getState();
            response = "HTTP/1.1 200 OK\r\n";
            response += "Content-Type: application/json\r\n";
            response += "Content-Length: " + std::to_string(state.length()) + "\r\n";
            response += "Connection: close\r\n\r\n";
            response += state;
        }
        else if (request.find("POST /reset") != std::string::npos) {
            game.reset();
            std::string state = game.getState();
            response = "HTTP/1.1 200 OK\r\n";
            response += "Content-Type: application/json\r\n";
            response += "Content-Length: " + std::to_string(state.length()) + "\r\n";
            response += "Connection: close\r\n\r\n";
            response += state;
        }
        else {
            response = "HTTP/1.1 404 Not Found\r\nConnection: close\r\n\r\n";
        }

        send(clientSocket, response.c_str(), response.length(), 0);
    }

    closesocket(clientSocket);
}

int main() {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        std::cerr << "WSAStartup failed\n";
        return 1;
    }
#endif

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed\n";
        return 1;
    }

    int opt = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt)) < 0) {
        std::cerr << "setsockopt failed\n";
        return 1;
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(serverSocket, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "Bind failed\n";
        return 1;
    }

    if (listen(serverSocket, 5) < 0) {
        std::cerr << "Listen failed\n";
        return 1;
    }

    std::cout << "Tic-Tac-Toe server running on http://localhost:8080\n";
    std::cout << "Press Ctrl+C to stop\n";

    while (true) {
        struct sockaddr_in clientAddr;
        socklen_t clientAddrLen = sizeof(clientAddr);
        
        SOCKET clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrLen);
        if (clientSocket != INVALID_SOCKET) {
            std::thread(handleClient, clientSocket).detach();
        }
    }

    closesocket(serverSocket);
#ifdef _WIN32
    WSACleanup();
#endif
    
    return 0;
}
