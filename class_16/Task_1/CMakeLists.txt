cmake_minimum_required(VERSION 3.16)
project(tree-viewer C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED IMPORTED_TARGET gtk4)

add_executable(tree-viewer main.c)
target_compile_options(tree-viewer PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(tree-viewer PRIVATE PkgConfig::GTK4)