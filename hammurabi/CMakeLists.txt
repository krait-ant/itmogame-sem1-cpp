cmake_minimum_required(VERSION 3.16)

project(hammurabi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hammurabi
    src/main.cpp
    src/console_io.cpp
    src/save_data.cpp
    src/game_modules.cpp
    src/flavor.cpp
    src/game_history.cpp
    src/end_game.cpp
    src/game.cpp
)

target_include_directories(hammurabi PRIVATE src)

if(MSVC)
    target_compile_options(hammurabi PRIVATE /W4)
else()
    target_compile_options(hammurabi PRIVATE -Wall -Wextra -Wpedantic)
endif()
