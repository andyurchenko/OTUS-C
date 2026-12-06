cmake_minimum_required(VERSION 3.16)
project(edu_logger C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(edu_logger_lib STATIC logger/edu_logger.c)

add_executable(edu_logger_demo main.c)

target_compile_options(edu_logger_demo PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(edu_logger_demo PRIVATE edu_logger_lib)
target_link_libraries(edu_logger_demo PRIVATE Threads::Threads)
target_link_options(edu_logger_demo PRIVATE -rdynamic)

target_include_directories(edu_logger_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/logger)
target_link_libraries(edu_logger_lib PRIVATE Threads::Threads)
target_compile_options(edu_logger_lib PRIVATE -Wall -Wextra -Wpedantic)
