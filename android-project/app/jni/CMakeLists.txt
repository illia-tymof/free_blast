cmake_minimum_required(VERSION 3.6...4.3)

project(FREE_BLAST)

set(PROJECT_DIR "$ENV{HOME}" CACHE PATH "Path to project")

set(SDL2_SOURCE_DIR "SDL" CACHE PATH "Path to SDL2 source directory")

add_subdirectory(${SDL2_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR}/sdl2-build)

add_subdirectory(src)