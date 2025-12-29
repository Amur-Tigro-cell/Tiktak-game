# Use Ubuntu as base
FROM ubuntu:22.04

# Install build essentials
RUN apt-get update && apt-get install -y \
    g++ \
    make \
    cmake \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /app

# Copy source files
COPY src/ ./src/
COPY CMakeLists.txt ./

# Build the application
RUN g++ -std=c++17 -o tictactoe src/main.cpp -lpthread

# Expose port
EXPOSE 8080

# Run the server
CMD ["./tictactoe"]
