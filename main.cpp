#include "sudoku_engine.h"
#include <iostream>
#include <string>
#include <limits>
#include <chrono>

// 显示菜单
void showMenu() {
    std::cout << "==========================\n";
    std::cout << "       数独游戏引擎        \n";
    std::cout << "==========================\n";
    std::cout << "1. 生成新的数独题目\n";
    std::cout << "2. 从文件加载数独题目\n";
    std::cout << "3. 保存数独题目到文件\n";
    std::cout << "4. 使用回溯法解题\n";
    std::cout << "5. 使用DLX算法解题\n";
    std::cout << "6. 手动填写数字\n";
    std::cout << "7. 获取解题提示\n";
    std::cout << "8. 显示当前数独\n";
    std::cout << "9. 检查数独是否有效\n";
    std::cout << "10. 退出程序\n";
    std::cout << "==========================\n";
    std::cout << "请选择操作 (1-10): ";
}

// 获取有效的整数输入
int getValidInt(int min, int max) {
    int value;
    while (true) {
        std::cin >> value;
        if (std::cin.fail() || value < min || value > max) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请重新输入 (" << min << "-" << max << "): ";
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

// 生成新的数独题目
void generatePuzzle(SudokuEngine& engine) {
    std::cout << "请选择难度级别：\n";
    std::cout << "1. 简单\n";
    std::cout << "2. 中等\n";
    std::cout << "3. 困难\n";
    std::cout << "请选择 (1-3): ";
    
    int choice = getValidInt(1, 3);
    SudokuEngine::Difficulty difficulty;
    
    switch (choice) {
        case 1:
            difficulty = SudokuEngine::Difficulty::EASY;
            std::cout << "生成简单难度数独题目...\n";
            break;
        case 2:
            difficulty = SudokuEngine::Difficulty::MEDIUM;
            std::cout << "生成中等难度数独题目...\n";
            break;
        case 3:
            difficulty = SudokuEngine::Difficulty::HARD;
            std::cout << "生成困难难度数独题目...\n";
            break;
        default:
            difficulty = SudokuEngine::Difficulty::MEDIUM;
    }
    
    engine.generatePuzzle(difficulty);
    std::cout << "数独题目生成完成！\n";
    engine.print();
    std::cout << "空格数量: " << engine.getEmptyCount() << "\n";
}

// 从文件加载数独题目
void loadPuzzle(SudokuEngine& engine) {
    std::string filename;
    std::cout << "请输入文件名: ";
    std::getline(std::cin, filename);
    
    if (engine.loadFromFile(filename)) {
        std::cout << "数独题目加载成功！\n";
        engine.print();
    } else {
        std::cout << "数独题目加载失败！请检查文件名和文件格式。\n";
    }
}

// 保存数独题目到文件
void savePuzzle(const SudokuEngine& engine) {
    std::string filename;
    std::cout << "请输入文件名: ";
    std::getline(std::cin, filename);
    
    if (engine.saveToFile(filename)) {
        std::cout << "数独题目保存成功！\n";
    } else {
        std::cout << "数独题目保存失败！\n";
    }
}

// 使用回溯法解题
void solveWithBacktracking(SudokuEngine& engine) {
    std::cout << "正在使用回溯法解题...\n";
    
    auto start = std::chrono::high_resolution_clock::now();
    bool solved = engine.solveBacktracking();
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    if (solved) {
        std::cout << "数独解题成功！用时: " << duration / 1000.0 << " ms\n";
        engine.print();
    } else {
        std::cout << "该数独无解！\n";
    }
}

// 使用DLX算法解题
void solveWithDLX(SudokuEngine& engine) {
    std::cout << "正在使用DLX算法解题...\n";
    
    auto start = std::chrono::high_resolution_clock::now();
    bool solved = engine.solveDLX();
    auto end = std::chrono::high_resolution_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    if (solved) {
        std::cout << "数独解题成功！用时: " << duration / 1000.0 << " ms\n";
        engine.print();
    } else {
        std::cout << "该数独无解！\n";
    }
}

// 手动填写数字
void fillCell(SudokuEngine& engine) {
    int row, col, value;
    
    std::cout << "请输入要填写的位置 (行 列)，从1开始: ";
    std::cin >> row >> col;
    row--;  // 转换为0-based索引
    col--;
    
    if (row < 0 || row >= 9 || col < 0 || col >= 9) {
        std::cout << "位置无效！\n";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    
    int currentValue = engine.getCell(row, col);
    if (currentValue != 0) {
        std::cout << "该位置已有数字: " << currentValue << "\n";
        std::cout << "是否覆盖？(y/n): ";
        char overwrite;
        std::cin >> overwrite;
        if (overwrite != 'y' && overwrite != 'Y') {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return;
        }
    }
    
    std::cout << "请输入要填写的数字 (1-9，0表示清空): ";
    value = getValidInt(0, 9);
    
    if (engine.setCell(row, col, value)) {
        std::cout << "数字填写成功！\n";
        engine.print();
        
        // 检查是否完成
        if (engine.isComplete()) {
            std::cout << "恭喜！您已成功完成数独！\n";
        }
    } else {
        std::cout << "数字填写无效！该位置不能填写数字 " << value << "。\n";
    }
}

// 获取解题提示
void getHint(const SudokuEngine& engine) {
    SudokuEngine::Hint hint = engine.getHint();
    
    if (hint.type == SudokuEngine::HintType::NONE) {
        std::cout << "没有找到可用的提示。建议尝试更高级的解题技巧或直接求解。\n";
    } else {
        std::cout << "提示: " << hint.description << "\n";
        std::cout << "位置: 行 " << hint.row + 1 << ", 列 " << hint.col + 1 << ", 数字: " << hint.value << "\n";
        
        // 显示提示位置
        std::vector<int> gridCopy;
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                gridCopy.push_back(engine.getCell(i, j));
            }
        }
        
        std::cout << "┌─────────┬─────────┬─────────┐\n";
        for (int i = 0; i < 9; i++) {
            if (i > 0 && i % 3 == 0) {
                std::cout << "├─────────┼─────────┼─────────┤\n";
            }
            
            std::cout << "│ ";
            
            for (int j = 0; j < 9; j++) {
                if (j > 0 && j % 3 == 0) {
                    std::cout << "│ ";
                }
                
                if (i == hint.row && j == hint.col) {
                    std::cout << hint.value << " ";  // 高亮显示提示的数字
                } else {
                    int value = gridCopy[i * 9 + j];
                    std::cout << (value == 0 ? ' ' : static_cast<char>('0' + value)) << " ";
                }
            }
            
            std::cout << "│\n";
        }
        std::cout << "└─────────┴─────────┴─────────┘\n";
    }
}

// 检查数独是否有效
void checkSudoku(const SudokuEngine& engine) {
    if (engine.isValid()) {
        std::cout << "当前数独状态有效！\n";
        if (engine.isComplete()) {
            std::cout << "数独已完成且正确！\n";
        } else {
            std::cout << "还有 " << engine.getEmptyCount() << " 个空格需要填写。\n";
        }
    } else {
        std::cout << "当前数独状态无效！存在重复数字。\n";
    }
}

int main() {
    SudokuEngine engine;
    bool running = true;
    
    std::cout << "欢迎使用高性能数独游戏引擎！\n";
    
    while (running) {
        showMenu();
        int choice = getValidInt(1, 10);
        
        switch (choice) {
            case 1:
                generatePuzzle(engine);
                break;
            case 2:
                loadPuzzle(engine);
                break;
            case 3:
                savePuzzle(engine);
                break;
            case 4:
                solveWithBacktracking(engine);
                break;
            case 5:
                solveWithDLX(engine);
                break;
            case 6:
                fillCell(engine);
                break;
            case 7:
                getHint(engine);
                break;
            case 8:
                engine.print();
                break;
            case 9:
                checkSudoku(engine);
                break;
            case 10:
                running = false;
                std::cout << "感谢使用数独游戏引擎，再见！\n";
                break;
        }
        
        if (running) {
            std::cout << "按Enter键继续...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cin.get();
        }
    }
    
    return 0;
}