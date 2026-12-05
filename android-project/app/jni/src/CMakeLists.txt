cmake_minimum_required(VERSION 3.6...4.3)

project(FREE_BLAST)
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${PROJECT_DIR}/src/*.cpp")
add_library(main SHARED)

target_sources(main PRIVATE ${PROJECT_SOURCES})
target_include_directories(main PRIVATE ${PROJECT_DIR}/include)

target_link_libraries(main SDL2::SDL2)