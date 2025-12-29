cmake_minimum_required(VERSION 3.10)
project(TicTacToe)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find jsoncpp
find_package(jsoncpp QUIET)

if(NOT jsoncpp_FOUND)
    message(STATUS "jsoncpp not found, will use header-only approach")
    # If jsoncpp is not found, we can modify the code to not use it
    # OR you can install it via vcpkg or other package manager
endif()

# Create executable
add_executable(tictactoe src/main.cpp)

# Link libraries based on platform
if(WIN32)
    target_link_libraries(tictactoe ws2_32)
else()
    target_link_libraries(tictactoe pthread)
endif()

# Link jsoncpp if found
if(jsoncpp_FOUND)
    target_link_libraries(tictactoe jsoncpp)
endif()

# Set output directory
set_target_properties(tictactoe PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Platform: ${CMAKE_SYSTEM_NAME}")
