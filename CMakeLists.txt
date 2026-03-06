cmake_minimum_required(VERSION 3.15)
project(BreakoutArcade VERSION 1.0.0 LANGUAGES C CXX)

# Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directory to build/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

# Turn off building Raylib examples to speed up the process
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
# Build Raylib as a static library
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# Find and link Raylib using FetchContent (downloads and builds locally)
include(FetchContent)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.0.tar.gz
)
FetchContent_MakeAvailable(raylib)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/game.cpp
    src/paddle.cpp
    src/ball.cpp
    src/brick.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE include)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
