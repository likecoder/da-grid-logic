cmake_minimum_required(VERSION 3.10)
project(SudokuEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(SudokuEngine main.cpp SudokuEngine.cpp)

# 优化选项
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(SudokuEngine PRIVATE -O3 -march=native)
endif()

if(MSVC)
    target_compile_options(SudokuEngine PRIVATE /O2 /arch:AVX2)
endif()
