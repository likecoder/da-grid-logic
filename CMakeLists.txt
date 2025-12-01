cmake_minimum_required(VERSION 3.10)
project(SudokuSolver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(sudoku main.cpp sudoku.cpp)
add_executable(sudoku_test test.cpp sudoku.cpp)

# 启用优化
if(MSVC)
    target_compile_options(sudoku PRIVATE /O2)
    target_compile_options(sudoku_test PRIVATE /O2)
else()
    target_compile_options(sudoku PRIVATE -O3)
    target_compile_options(sudoku_test PRIVATE -O3)
endif()
