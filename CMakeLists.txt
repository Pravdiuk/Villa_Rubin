cmake_minimum_required(VERSION 3.16)
project(VilaRubin LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(VilaRubin
        src/main.cpp
        src/CommandParser.cpp
        src/GameLoop.cpp
        src/Location.cpp
        src/Player.cpp
        src/World.cpp
)
target_include_directories(VilaRubin PRIVATE include)

