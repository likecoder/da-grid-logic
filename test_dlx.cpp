#include "sudoku.h"
#include <iostream>
#include <chrono>

int main() {
    // 简单数独题目
    std::string easySudoku = "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79";
    Sudoku sudoku(easySudoku);
    
    std::cout << "原始数独盘面：\n";
    sudoku.printBoard();
    
    // 记录开始时间
    auto start = std::chrono::high_resolution_clock::now();
    
    // 使用DLX算法解题
    bool solved = sudoku.solveDLX();
    
    // 记录结束时间
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
    if (solved) {
        std::cout << "\n解题成功！耗时：" << duration << "毫秒\n";
        std::cout << "解答后的盘面：\n";
        sudoku.printBoard();
    } else {
        std::cout << "\n该数独无解！\n";
    }
    
    return 0;
}
