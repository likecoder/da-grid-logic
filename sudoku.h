#ifndef SUDOKU_H
#define SUDOKU_H

#include <array>
#include <vector>
#include <string>
#include <random>
#include <iostream>

const int SIZE = 9;
const int BOX_SIZE = 3;
const int EMPTY = 0;

class Sudoku {
public:
    Sudoku();
    Sudoku(const std::string& str);
    Sudoku(const std::array<std::array<int, SIZE>, SIZE>& board);
    
    bool solveBacktrack();
    bool solveDLX();
    bool generatePuzzle(int difficulty = 1);
    
    std::string getBoardString() const;
    void printBoard() const;
    
    bool isValid() const;
    bool isSolved() const;
    
    void setCell(int row, int col, int value);
    int getCell(int row, int col) const;
    
    std::vector<std::pair<int, int>> getEmptyCells() const;
    std::pair<int, int> getHint() const;
    
    enum Difficulty { EASY = 1, MEDIUM = 2, HARD = 3 };
    
private:
    std::array<std::array<int, SIZE>, SIZE> board;
    std::array<int, SIZE> rows; // 位掩码，记录每行已使用的数字
    std::array<int, SIZE> cols; // 位掩码，记录每列已使用的数字
    std::array<int, SIZE> boxes; // 位掩码，记录每宫已使用的数字
    
    std::mt19937 rng;
    
    void initializeBitmasks();
    bool isValidMove(int row, int col, int value) const;
public:
    int countSolutions();
private:
    
    // DLX相关结构和函数
    struct Node {
        int row, col;
        Node *left, *right, *up, *down;
        Node* column;
        int size;
    };
    
    Node* root;
    std::vector<Node*> headerNodes;
    std::vector<std::vector<Node*>> dlxRows;
    
    void buildDLX();
    void cover(Node* colNode);
    void uncover(Node* colNode);
    bool searchDLX(std::vector<int>& solution);
    void cleanupDLX();
    
    // 提示功能相关函数
    std::pair<int, int> findHiddenSingle() const;
    std::pair<int, int> findNakedSingle() const;
};

#endif // SUDOKU_H
