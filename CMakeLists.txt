cmake_minimum_required(VERSION 3.29)
project(2048C C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake_modules)

set(SDL2_PATH ${CMAKE_SOURCE_DIR}/SDL2/x86_64-w64-mingw32)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIR})

add_executable(2048C main.c
        Cell.c
        Cell.h
        GameObject.c
        GameObject.h
        Grid.c
        Grid.h
        Window.c
        Window.h)

target_link_libraries(${PROJECT_NAME} ${SDL2_LIBRARY})
