cmake_minimum_required(VERSION 3.16)

project(MysteryWorld
    VERSION 1.0.0
    DESCRIPTION "An object-oriented console simulation of a room full of entities"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Default to a Release build if the user did not pick a configuration.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(mysteryworld
    src/main.cpp
    src/Entity.cpp
    src/AnimateEntity.cpp
    src/Room.cpp
    src/Game.cpp)

target_include_directories(mysteryworld PRIVATE include)

if(MSVC)
    target_compile_options(mysteryworld PRIVATE /W4)
else()
    target_compile_options(mysteryworld PRIVATE -Wall -Wextra -Wpedantic)
endif()
