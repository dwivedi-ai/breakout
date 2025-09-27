cmake_minimum_required(VERSION 3.10)
project(breakout)

find_package(raylib REQUIRED)

add_executable(breakout
    src/main.c
    src/game.c
    src/menu.c
    src/audio.c
)

target_link_libraries(breakout PRIVATE raylib)

target_include_directories(breakout PRIVATE ${raylib_INCLUDE_DIRS})