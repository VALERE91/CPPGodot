cmake_minimum_required(VERSION 3.15)
project(MyGodotGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Setup Corrosion (For Rust)
# We need this to build your network library
include(FetchContent)
FetchContent_Declare(
    Corrosion
    GIT_REPOSITORY https://github.com/corrosion-rs/corrosion.git
    GIT_TAG v0.6.0
)
FetchContent_MakeAvailable(Corrosion)

# Fetch godot-cpp (Standard Godot Req)
# This is the C++ binding for the engine
FetchContent_Declare(
    godot-cpp
    GIT_REPOSITORY https://github.com/godotengine/godot-cpp.git
    GIT_TAG 4.5  # Match the Godot version!
)
FetchContent_MakeAvailable(godot-cpp)

# Fetch the Network Library
# This pulls your code from GitHub and builds the Rust static lib
FetchContent_Declare(
    snl
    GIT_REPOSITORY https://github.com/VALERE91/snl.git
    GIT_TAG master
)
FetchContent_MakeAvailable(snl)

add_subdirectory(server)
add_subdirectory(client)
add_subdirectory(godot_client)