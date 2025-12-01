#ifndef SUDOKU_ENGINE_H
#define SUDOKU_ENGINE_H

#include <array>
#include <vector>
#include <string>
#include <random>

class SudokuEngine {
public:
    static const int SIZE = 9;
    static const int SUB_SIZE = 3;
    static const int EMPTY = 0;

    SudokuEngine();

    // 输入输出功能
    bool parseInput(const std::string& input);
    bool loadFromFile(const std::string& filename);
    void printBoard() const;

    // 解题功能
    bool solveBacktracking();
    bool solveDLX();
    int countSolutions();

    // 出题功能
    void generatePuzzle(int difficulty = 1);
    int getDifficulty() const;

    // 提示功能
    bool getHint(int& row, int& col, int& value);

    // 盘面操作
    void setCell(int row, int col, int value);
    int getCell(int row, int col) const;
    void reset();
    void printSolution() const;
    const std::array<std::array<int, SIZE>, SIZE>& getSolution() const;


private:
    std::array<std::array<int, SIZE>, SIZE> board;
    std::array<std::array<int, SIZE>, SIZE> solution;
    int difficultyLevel;
    std::mt19937 rng;

    // 回溯法辅助函数
    bool backtrack();
    void initBitmask(std::array<int, SIZE>& rows, std::array<int, SIZE>& cols, std::array<int, SIZE>& boxes);
    int getPossibleValues(int row, int col, const std::array<int, SIZE>& rows, const std::array<int, SIZE>& cols, const std::array<int, SIZE>& boxes) const;

    // DLX算法辅助类
    class DLXNode {
    public:
        DLXNode* left; DLXNode* right; DLXNode* up; DLXNode* down;
        DLXNode* column; int row; int size;
        DLXNode() : left(this), right(this), up(this), down(this), column(this), row(-1), size(0) {}
    };

    void dlxCover(DLXNode* col);
    void dlxUncover(DLXNode* col);
    bool dlxSearch(int k, std::vector<int>& solution);
    void buildDLXMatrix();
    std::vector<std::vector<int>> dlxMatrix;
    DLXNode* dlxRoot;
    std::vector<DLXNode*> dlxColumns;

    // 出题辅助函数
    void generateFullBoard();
    bool removeCells(int count);
    int calculateDifficulty();

    // 提示辅助函数
    bool findHiddenSingle(int& row, int& col, int& value);
    bool findNakedSingle(int& row, int& col, int& value);

    // 工具函数
    int getBoxIndex(int row, int col) const;
    bool isValid(int row, int col, int value) const;
    void shuffleArray(std::array<int, SIZE>& arr);
};

#endif // SUDOKU_ENGINE_H
