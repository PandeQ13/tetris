cmake_minimum_required(VERSION 3.16)
project(tetris_c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)
FetchContent_MakeAvailable(raylib)

add_executable(tetris
    src/main.c
    # Dodaj kolejne pliki .c po ich utworzeniu, np.:
    # src/ui.c
    # src/game.c
)
target_include_directories(tetris PRIVATE src)
target_link_libraries(tetris PRIVATE raylib)

if(UNIX AND NOT APPLE)
    target_link_libraries(tetris PRIVATE m)
endif()

if(APPLE)
    target_link_libraries(tetris PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()