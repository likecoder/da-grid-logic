cmake_minimum_required(VERSION 3.10)
project(SudokuEngine)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加源文件
set(SOURCES
    main.cpp
    sudoku_engine.cpp
)

# 添加头文件
set(HEADERS
    sudoku_engine.h
)

# 创建可执行文件
add_executable(sudoku ${SOURCES} ${HEADERS})

# 设置编译选项
if(MSVC)
    target_compile_options(sudoku PRIVATE /W4 /WX)
else()
    target_compile_options(sudoku PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# 安装目标
install(TARGETS sudoku DESTINATION bin)