cmake_minimum_required(VERSION 3.6...4.3)

project(FREE_BLAST)

set(SDL2_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/SDL" CACHE PATH "Path to SDL2 source directory")
set(GRAPHIC_LAYER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/graphic_layer")

add_subdirectory("${SDL2_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/sdl2-build")

file(
        GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${GRAPHIC_LAYER_DIR}/src/*.cpp"
)

add_library(main SHARED)

target_compile_options(main PRIVATE -std=c++20 -Wall -Wextra)

target_include_directories(
        main PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${GRAPHIC_LAYER_DIR}/include"
)

target_sources(main PRIVATE ${PROJECT_SOURCES})

target_link_libraries(
        main PRIVATE
        SDL2::SDL2
        SDL2::SDL2main
)