#include "sudoku.h"
#include <iostream>
#include <cassert>

void testBacktrackSolver() {
    std::cout << "测试回溯法解题...";
    
    // 测试1：简单数独
    std::string easySudoku = "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79";
    Sudoku sudoku1(easySudoku);
    assert(sudoku1.solveBacktrack() == true);
    assert(sudoku1.isSolved() == true);
    
    // 测试2：中等数独
    std::string mediumSudoku = "....14....3....2...7..........9...3.6.1.5.7.8.2...6..........4...8....5....91....";
    Sudoku sudoku2(mediumSudoku);
    assert(sudoku2.solveBacktrack() == true);
    assert(sudoku2.isSolved() == true);
    
    // 测试3：无解数独
    std::string invalidSudoku = "11.................................................................................";
    Sudoku sudoku3(invalidSudoku);
    assert(sudoku3.isValid() == false);
    
    std::cout << "通过！\n";
}

void testDLXSolver() {
    std::cout << "测试DLX算法解题...";
    
    // 测试1：简单数独
    std::string easySudoku = "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79";
    Sudoku sudoku1(easySudoku);
    assert(sudoku1.solveDLX() == true);
    assert(sudoku1.isSolved() == true);
    
    // 测试2：中等数独
    std::string mediumSudoku = "....14....3....2...7..........9...3.6.1.5.7.8.2...6..........4...8....5....91....";
    Sudoku sudoku2(mediumSudoku);
    assert(sudoku2.solveDLX() == true);
    assert(sudoku2.isSolved() == true);
    
    std::cout << "通过！\n";
}

void testPuzzleGenerator() {
    std::cout << "测试数独生成器...";
    
    // 测试简单难度
    Sudoku sudoku1;
    assert(sudoku1.generatePuzzle(Sudoku::EASY) == true);
    assert(sudoku1.isValid() == true);
    
    // 测试中等难度
    Sudoku sudoku2;
    assert(sudoku2.generatePuzzle(Sudoku::MEDIUM) == true);
    assert(sudoku2.isValid() == true);
    
    // 测试困难难度
    Sudoku sudoku3;
    assert(sudoku3.generatePuzzle(Sudoku::HARD) == true);
    assert(sudoku3.isValid() == true);
    
    std::cout << "通过！\n";
}

void testHintFunction() {
    std::cout << "测试提示功能...";
    
    // 测试唯余法
    std::string sudokuWithNakedSingle = "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79";
    Sudoku sudoku1(sudokuWithNakedSingle);
    auto hint1 = sudoku1.getHint();
    assert(hint1.first != -1);
    
    std::cout << "通过！\n";
}

void testCountSolutions() {
    std::cout << "测试解计数功能...";
    
    // 测试唯一解
    std::string uniqueSolutionSudoku = "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79";
    Sudoku sudoku1(uniqueSolutionSudoku);
    assert(sudoku1.countSolutions() == 1);
    
    // 测试多解
    std::string multipleSolutionsSudoku = "53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8.....";
    Sudoku sudoku2(multipleSolutionsSudoku);
    assert(sudoku2.countSolutions() > 1);
    
    std::cout << "通过！\n";
}

int main() {
    std::cout << "===== 数独引擎测试 =====\n";
    
    testBacktrackSolver();
    testDLXSolver();
    testPuzzleGenerator();
    testHintFunction();
    testCountSolutions();
    
    std::cout << "\n所有测试通过！\n";
    
    return 0;
}
