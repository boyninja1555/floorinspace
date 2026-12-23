cmake_minimum_required(VERSION 3.3...4.2)
project(floorinspace LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Libraries
add_subdirectory(vendor/raylib)

# Executable
add_executable(floorinspace)
target_sources(floorinspace PRIVATE
    src/main.cpp
    src/celestial-body.cpp)
target_include_directories(floorinspace PRIVATE include)
target_link_libraries(floorinspace PRIVATE raylib)
