cmake_minimum_required(VERSION 3.28)

project(AOC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(DAY "1" CACHE STRING "AOC day to build")

set(DAY_DIR "${CMAKE_SOURCE_DIR}/day${DAY}")
if(NOT EXISTS "${DAY_DIR}/main.cpp")
    message(FATAL_ERROR "No solution for day ${DAY}")
endif()

add_executable(advent
    "${DAY_DIR}/main.cpp"
)

target_compile_options(advent PRIVATE -g)
target_link_options(advent PRIVATE -g)
