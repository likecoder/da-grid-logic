#include "SudokuEngine.h"
#include <iostream>
#include <string>
#include <limits>
#include <algorithm>
#include <chrono>
#include <functional>

void showMenu() {
    std::cout << "========================================\n";
    std::cout << "           数独游戏引擎                 \n";
    std::cout << "========================================\n";
    std::cout << "1. 从字符串输入数独题目\n";
    std::cout << "2. 从文件加载数独题目\n";
    std::cout << "3. 生成数独题目\n";
    std::cout << "4. 使用回溯法解题\n";
    std::cout << "5. 使用DLX算法解题\n";
    std::cout << "6. 检查题目是否有唯一解\n";
    std::cout << "7. 获取解题提示\n";
    std::cout << "8. 显示当前盘面\n";
    std::cout << "9. 重置盘面\n";
    std::cout << "0. 退出程序\n";
    std::cout << "========================================\n";
    std::cout << "请选择操作: ";
}

int main() {
    SudokuEngine engine;
    int choice;
    
    do {
        showMenu();
        std::cin >> choice;
        
        // 清除输入缓冲区
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                std::string input;
                std::cout << "请输入81个字符的数独题目（数字1-9，空格或.表示空）: ";
                std::getline(std::cin, input);
                
                // 移除所有空格
                input.erase(std::remove_if(input.begin(), input.end(), 
                    [](char c) { return std::isspace(c); }), input.end());
                
                if (engine.parseInput(input)) {
                    std::cout << "输入成功！\n";
                    engine.printBoard();
                } else {
                    std::cout << "输入无效！请确保输入81个有效字符。\n";
                }
                break;
            }
            case 2: {
                std::string filename;
                std::cout << "请输入数独题目文件路径: ";
                std::getline(std::cin, filename);
                
                if (engine.loadFromFile(filename)) {
                    std::cout << "加载成功！\n";
                    engine.printBoard();
                } else {
                    std::cout << "加载失败！请检查文件路径是否正确。\n";
                }
                break;
            }
            case 3: {
                int difficulty;
                std::cout << "请选择难度级别（1-简单，2-中等，3-困难）: ";
                std::cin >> difficulty;
                
                if (difficulty < 1 || difficulty > 3) {
                    std::cout << "难度级别无效！将使用默认难度（简单）。\n";
                    difficulty = 1;
                }
                
                auto start = std::chrono::high_resolution_clock::now();
                engine.generatePuzzle(difficulty);
                auto end = std::chrono::high_resolution_clock::now();
                
                std::chrono::duration<double> elapsed = end - start;
                
                std::cout << "数独题目生成成功！（耗时: " << elapsed.count() << "秒）\n";
                std::cout << "当前难度级别: ";
                switch (engine.getDifficulty()) {
                    case 1: std::cout << "简单\n";
                    case 2: std::cout << "中等\n";
                    case 3: std::cout << "困难\n";
                }
                engine.printBoard();
                break;
            }
            case 4: {
                std::cout << "正在使用回溯法解题...\n";
                auto start = std::chrono::high_resolution_clock::now();
                bool solved = engine.solveBacktracking();
                auto end = std::chrono::high_resolution_clock::now();
                
                std::chrono::duration<double> elapsed = end - start;
                
                if (solved) {
                    std::cout << "解题成功！（耗时: " << elapsed.count() << "秒）\n";
                    engine.printSolution();
                } else {
                    std::cout << "该数独题目无解！（耗时: " << elapsed.count() << "秒）\n";
                }
                break;
            }
            case 5: {
                std::cout << "正在使用DLX算法解题...\n";
                auto start = std::chrono::high_resolution_clock::now();
                bool solved = engine.solveDLX();
                auto end = std::chrono::high_resolution_clock::now();
                
                std::chrono::duration<double> elapsed = end - start;
                
                if (solved) {
                    std::cout << "解题成功！（耗时: " << elapsed.count() << "秒）\n";
                    engine.printSolution();
                } else {
                    std::cout << "该数独题目无解！（耗时: " << elapsed.count() << "秒）\n";
                }
                break;
            }
            case 6: {
                std::cout << "正在检查解的唯一性...\n";
                auto start = std::chrono::high_resolution_clock::now();
                int solutions = engine.countSolutions();
                auto end = std::chrono::high_resolution_clock::now();
                
                std::chrono::duration<double> elapsed = end - start;
                
                if (solutions == 0) {
                    std::cout << "该数独题目无解！（耗时: " << elapsed.count() << "秒）\n";
                } else if (solutions == 1) {
                    std::cout << "该数独题目有唯一解！（耗时: " << elapsed.count() << "秒）\n";
                } else {
                    std::cout << "该数独题目有" << solutions << "个解！（耗时: " << elapsed.count() << "秒）\n";
                }
                break;
            }
            case 7: {
                int row, col, value;
                std::cout << "正在寻找解题提示...\n";
                
                if (engine.getHint(row, col, value)) {
                    std::cout << "找到提示！\n";
                    std::cout << "在第" << row + 1 << "行，第" << col + 1 << "列填入数字" << value << "\n";
                } else {
                    std::cout << "抱歉，没有找到可用的提示。建议尝试更高级的解题技巧。\n";
                }
                break;
            }
            case 8: {
                std::cout << "当前数独盘面: \n";
                engine.printBoard();
                break;
            }
            case 9: {
                engine.reset();
                std::cout << "盘面已重置！\n";
                break;
            }
            case 0: {
                std::cout << "感谢使用数独游戏引擎！再见！\n";
                break;
            }
            default: {
                std::cout << "无效的选择！请输入0-9之间的数字。\n";
                break;
            }
        }
        
        if (choice != 0) {
            std::cout << "\n按回车键继续...\n";
            std::cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}
