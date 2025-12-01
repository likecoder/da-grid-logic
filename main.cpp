#include "sudoku.h"
#include <iostream>
#include <string>
#include <limits>
#include <fstream>

void printMenu() {
    std::cout << "\n===== 数独游戏引擎 =====\n";
    std::cout << "1. 手动输入数独题目\n";
    std::cout << "2. 从文件读取数独题目\n";
    std::cout << "3. 生成新的数独题目\n";
    std::cout << "4. 使用回溯法解题\n";
    std::cout << "5. 使用DLX算法解题\n";
    std::cout << "6. 获取解题提示\n";
    std::cout << "7. 显示当前盘面\n";
    std::cout << "0. 退出\n";
    std::cout << "请选择操作: ";
}

std::string getInputBoard() {
    std::string input;
    std::cout << "请输入数独题目（81个字符，空格或.表示空格）: \n";
    std::cout << "例如: 53..7....6..195....98....6.8...6...34..8.3..17...2...6.6....28....419..5....8..79\n";
    std::cout << "输入: ";
    std::cin >> input;
    
    // 清理输入，确保长度为81
    std::string cleaned;
    for (char c : input) {
        if (c >= '1' && c <= '9' || c == '.' || c == ' ') {
            cleaned += (c == ' ') ? '.' : c;
        }
    }
    if (cleaned.size() < 81) {
        cleaned.append(81 - cleaned.size(), '.');
    } else if (cleaned.size() > 81) {
        cleaned = cleaned.substr(0, 81);
    }
    
    return cleaned;
}

std::string readBoardFromFile() {
    std::string filename;
    std::cout << "请输入文件名: ";
    std::cin >> filename;
    
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "无法打开文件！\n";
        return "";
    }
    
    std::string input;
    std::string line;
    while (std::getline(file, line)) {
        for (char c : line) {
            if (c >= '1' && c <= '9' || c == '.' || c == ' ') {
                input += (c == ' ') ? '.' : c;
            }
        }
    }
    
    // 清理输入，确保长度为81
    if (input.size() < 81) {
        input.append(81 - input.size(), '.');
    } else if (input.size() > 81) {
        input = input.substr(0, 81);
    }
    
    return input;
}

int main() {
    Sudoku sudoku;
    int choice;
    
    do {
        printMenu();
        std::cin >> choice;
        
        // 清除输入缓冲区
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                std::string input = getInputBoard();
                sudoku = Sudoku(input);
                std::cout << "数独题目已输入！\n";
                sudoku.printBoard();
                break;
            }
            case 2: {
                std::string input = readBoardFromFile();
                if (!input.empty()) {
                    sudoku = Sudoku(input);
                    std::cout << "数独题目已从文件读取！\n";
                    sudoku.printBoard();
                }
                break;
            }
            case 3: {
                int difficulty;
                std::cout << "请选择难度（1-简单，2-中等，3-困难）: ";
                std::cin >> difficulty;
                if (difficulty < 1 || difficulty > 3) difficulty = 1;
                
                if (sudoku.generatePuzzle(difficulty)) {
                    std::cout << "数独题目已生成！\n";
                    sudoku.printBoard();
                } else {
                    std::cout << "生成题目失败，请重试！\n";
                }
                break;
            }
            case 4: {
                std::cout << "正在使用回溯法解题...\n";
                Sudoku solver(sudoku);
                if (solver.solveBacktrack()) {
                    std::cout << "解题成功！\n";
                    solver.printBoard();
                } else {
                    std::cout << "该数独无解！\n";
                }
                break;
            }
            case 5: {
                std::cout << "正在使用DLX算法解题...\n";
                Sudoku solver(sudoku);
                if (solver.solveDLX()) {
                    std::cout << "解题成功！\n";
                    solver.printBoard();
                } else {
                    std::cout << "该数独无解！\n";
                }
                break;
            }
            case 6: {
                auto hint = sudoku.getHint();
                if (hint.first != -1) {
                    int row = hint.first / SIZE;
                    int col = hint.first % SIZE;
                    std::cout << "提示：在第" << row + 1 << "行，第" << col + 1 << "列填入数字" << hint.second << "\n";
                } else {
                    std::cout << "没有基础提示可用，请尝试更高级的技巧！\n";
                }
                break;
            }
            case 7: {
                std::cout << "当前数独盘面：\n";
                sudoku.printBoard();
                break;
            }
            case 0: {
                std::cout << "感谢使用数独游戏引擎！\n";
                break;
            }
            default: {
                std::cout << "无效选择，请重新输入！\n";
                break;
            }
        }
        
    } while (choice != 0);
    
    return 0;
}
