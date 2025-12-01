#ifndef SUDOKU_ENGINE_H
#define SUDOKU_ENGINE_H

#include <vector>
#include <string>
#include <random>
#include <memory>

// 数独游戏引擎类
class SudokuEngine {
public:
    // 难度等级枚举
    enum class Difficulty { EASY, MEDIUM, HARD };
    
    // 提示类型枚举
    enum class HintType { NONE, ELIMINATION, ONLY_POSSIBILITY, HIDDEN_SINGLE };
    
    // 提示结果结构
    struct Hint {
        int row;
        int col;
        int value;
        HintType type;
        std::string description;
    };

    // 构造函数
    SudokuEngine();
    
    // 从字符串加载数独题目 (81字符，空格或0表示空格子)
    bool loadFromStr(const std::string& puzzle);
    
    // 从文件加载数独题目
    bool loadFromFile(const std::string& filename);
    
    // 保存数独题目到文件
    bool saveToFile(const std::string& filename) const;
    
    // 清空当前数独
    void clear();
    
    // 打印数独到控制台
    void print() const;
    
    // 检查数独是否有效
    bool isValid() const;
    
    // 检查数独是否已完成
    bool isComplete() const;
    
    // 设置指定位置的数字
    bool setCell(int row, int col, int value);
    
    // 获取指定位置的数字
    int getCell(int row, int col) const;
    
    // 获取指定位置的可能数字（位掩码表示）
    unsigned short getPossibleValues(int row, int col) const;
    
    // 使用回溯法解题
    bool solveBacktracking();
    
    // 使用DLX算法解题
    bool solveDLX();
    
    // 生成新的数独题目
    void generatePuzzle(Difficulty difficulty);
    
    // 获取解题提示
    Hint getHint() const;
    
    // 获取数独难度
    Difficulty getDifficulty() const;
    
    // 获取数独字符串表示
    std::string toString() const;
    
    // 获取空格数量
    int getEmptyCount() const;

private:
    // 数独盘面 (使用一维数组表示9x9网格)
    std::vector<int> grid;
    
    // 行、列、宫的数字使用情况 (位掩码表示)
    std::vector<unsigned short> rows;  // 每一行已使用的数字
    std::vector<unsigned short> cols;  // 每一列已使用的数字
    std::vector<unsigned short> boxes; // 每一宫已使用的数字
    
    // 随机数生成器
    std::mt19937 rng;
    
    // 当前数独的难度
    Difficulty currentDifficulty;
    
    // 更新位掩码
    void updateMask(int row, int col, int value, bool isSet);
    
    // 检查在指定位置放置数字是否有效
    bool isValidMove(int row, int col, int value) const;
    
    // 获取宫格索引
    int getBoxIndex(int row, int col) const;
    
    // 回溯法解题的递归实现
    bool solveBacktrackingImpl();
    
    // 生成完整的终盘
    void generateCompleteGrid();
    
    // 使用洗牌算法生成随机排列
    void shuffleNumbers(std::vector<int>& numbers);
    
    // 挖洞生成题目
    void digHoles(int count);
    
    // 检查题目是否有唯一解
    bool hasUniqueSolution();
    
    // 计算数独难度
    Difficulty calculateDifficulty() const;
    
    // DLX算法相关类和方法
    class DLXNode {
    public:
        DLXNode *left, *right, *up, *down;
        DLXNode *colHeader;
        int row, col;
        int count;
    
        DLXNode();
    };
    
    // DLX算法实现
    bool solveDLXImpl();
    
    // 构建DLX矩阵
    void buildDLXMatrix();
    
    // 覆盖列
    void coverColumn(DLXNode* colNode);
    
    // 恢复列
    void uncoverColumn(DLXNode* colNode);
    
    // DLX搜索
    bool searchDLX(int k);
    
    // 清理DLX数据结构
    void cleanupDLX();
    
    // DLX相关成员
    DLXNode* dlxRoot;
    std::vector<DLXNode*> dlxNodes;
    std::vector<std::vector<int>> dlxSolutions;
};

#endif // SUDOKU_ENGINE_H