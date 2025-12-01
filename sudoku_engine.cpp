#include "sudoku_engine.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <functional>

// 构造函数
SudokuEngine::SudokuEngine() : grid(81, 0), rows(9, 0), cols(9, 0), boxes(9, 0), 
                             currentDifficulty(Difficulty::MEDIUM), dlxRoot(nullptr) {
    // 初始化随机数生成器
    auto now = std::chrono::high_resolution_clock::now();
    auto seed = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();
    rng.seed(seed);
}

// 从字符串加载数独题目
bool SudokuEngine::loadFromStr(const std::string& puzzle) {
    if (puzzle.length() != 81) {
        return false;
    }
    
    clear();
    
    for (int i = 0; i < 81; i++) {
        char c = puzzle[i];
        int value = 0;
        
        if (c >= '1' && c <= '9') {
            value = c - '0';
        } else if (c != '0' && c != '.') {
            return false;
        }
        
        int row = i / 9;
        int col = i % 9;
        
        if (value != 0) {
            if (!setCell(row, col, value)) {
                return false;
            }
        }
    }
    
    return true;
}

// 从文件加载数独题目
bool SudokuEngine::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    std::string puzzle;
    std::string line;
    
    while (std::getline(file, line)) {
        // 过滤掉非数字字符和空格
        for (char c : line) {
            if ((c >= '0' && c <= '9') || c == '.') {
                puzzle += c;
            }
        }
    }
    
    file.close();
    
    return loadFromStr(puzzle);
}

// 保存数独题目到文件
bool SudokuEngine::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    for (int i = 0; i < 9; i++) {
        if (i > 0 && i % 3 == 0) {
            file << "------+-------+------\n";
        }
        
        for (int j = 0; j < 9; j++) {
            if (j > 0 && j % 3 == 0) {
                file << "| ";
            }
            
            int value = grid[i * 9 + j];
            file << (value == 0 ? '.' : static_cast<char>('0' + value));
            file << (j == 8 ? "\n" : " ");
        }
    }
    
    file.close();
    return true;
}

// 清空当前数独
void SudokuEngine::clear() {
    grid.assign(81, 0);
    rows.assign(9, 0);
    cols.assign(9, 0);
    boxes.assign(9, 0);
    cleanupDLX();
}

// 打印数独到控制台
void SudokuEngine::print() const {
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
            
            int value = grid[i * 9 + j];
            std::cout << (value == 0 ? ' ' : static_cast<char>('0' + value));
            std::cout << " ";
        }
        
        std::cout << "│\n";
    }
    
    std::cout << "└─────────┴─────────┴─────────┘\n";
}

// 检查数独是否有效
bool SudokuEngine::isValid() const {
    // 检查每行、每列、每宫是否有重复数字
    for (int i = 0; i < 9; i++) {
        unsigned short rowMask = 0;
        unsigned short colMask = 0;
        unsigned short boxMask = 0;
        
        for (int j = 0; j < 9; j++) {
            // 检查行
            int rowValue = grid[i * 9 + j];
            if (rowValue != 0) {
                unsigned short mask = 1 << (rowValue - 1);
                if (rowMask & mask) {
                    return false;
                }
                rowMask |= mask;
            }
            
            // 检查列
            int colValue = grid[j * 9 + i];
            if (colValue != 0) {
                unsigned short mask = 1 << (colValue - 1);
                if (colMask & mask) {
                    return false;
                }
                colMask |= mask;
            }
            
            // 检查宫
            int boxRow = (i / 3) * 3 + (j / 3);
            int boxCol = (i % 3) * 3 + (j % 3);
            int boxValue = grid[boxRow * 9 + boxCol];
            if (boxValue != 0) {
                unsigned short mask = 1 << (boxValue - 1);
                if (boxMask & mask) {
                    return false;
                }
                boxMask |= mask;
            }
        }
    }
    
    return true;
}

// 检查数独是否已完成
bool SudokuEngine::isComplete() const {
    for (int value : grid) {
        if (value == 0) {
            return false;
        }
    }
    return isValid();
}

// 设置指定位置的数字
bool SudokuEngine::setCell(int row, int col, int value) {
    if (row < 0 || row >= 9 || col < 0 || col >= 9) {
        return false;
    }
    
    if (value < 0 || value > 9) {
        return false;
    }
    
    int index = row * 9 + col;
    int oldValue = grid[index];
    
    // 如果值相同，直接返回
    if (oldValue == value) {
        return true;
    }
    
    // 如果旧值不为0，先清除它
    if (oldValue != 0) {
        updateMask(row, col, oldValue, false);
    }
    
    // 如果新值不为0，检查是否有效并设置
    if (value != 0) {
        if (!isValidMove(row, col, value)) {
            // 恢复旧值
            if (oldValue != 0) {
                updateMask(row, col, oldValue, true);
            }
            return false;
        }
        updateMask(row, col, value, true);
    }
    
    grid[index] = value;
    return true;
}

// 获取指定位置的数字
int SudokuEngine::getCell(int row, int col) const {
    if (row < 0 || row >= 9 || col < 0 || col >= 9) {
        return -1;
    }
    return grid[row * 9 + col];
}

// 获取指定位置的可能数字（位掩码表示）
unsigned short SudokuEngine::getPossibleValues(int row, int col) const {
    if (row < 0 || row >= 9 || col < 0 || col >= 9) {
        return 0;
    }
    
    if (grid[row * 9 + col] != 0) {
        return 0;  // 格子已填充，没有可能的数字
    }
    
    int boxIndex = getBoxIndex(row, col);
    unsigned short used = rows[row] | cols[col] | boxes[boxIndex];
    return 0x1FF ^ used;  // 0x1FF 是9位全1，表示1-9
}

// 使用回溯法解题
bool SudokuEngine::solveBacktracking() {
    // 保存当前状态以便失败时恢复
    std::vector<int> backupGrid = grid;
    std::vector<unsigned short> backupRows = rows;
    std::vector<unsigned short> backupCols = cols;
    std::vector<unsigned short> backupBoxes = boxes;
    
    bool solved = solveBacktrackingImpl();
    
    if (!solved) {
        // 恢复到原始状态
        grid = backupGrid;
        rows = backupRows;
        cols = backupCols;
        boxes = backupBoxes;
    }
    
    return solved;
}

// 使用DLX算法解题
bool SudokuEngine::solveDLX() {
    // 保存当前状态
    std::vector<int> backupGrid = grid;
    
    cleanupDLX();
    buildDLXMatrix();
    bool solved = solveDLXImpl();
    
    if (!solved) {
        // 恢复到原始状态
        grid = backupGrid;
    }
    
    cleanupDLX();
    return solved;
}

// 生成新的数独题目
void SudokuEngine::generatePuzzle(Difficulty difficulty) {
    clear();
    
    // 生成完整的终盘
    generateCompleteGrid();
    
    // 根据难度挖洞
    int holesCount = 0;
    switch (difficulty) {
        case Difficulty::EASY:
            holesCount = 40;  // 简单难度：保留51个数字
            break;
        case Difficulty::MEDIUM:
            holesCount = 50;  // 中等难度：保留41个数字
            break;
        case Difficulty::HARD:
            holesCount = 55;  // 困难难度：保留36个数字
            break;
    }
    
    digHoles(holesCount);
    currentDifficulty = difficulty;
}

// 获取解题提示
SudokuEngine::Hint SudokuEngine::getHint() const {
    Hint hint = { -1, -1, 0, HintType::NONE, "" };
    
    // 寻找只能填一个数字的格子（唯余法）
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid[i * 9 + j] == 0) {
                unsigned short possible = getPossibleValues(i, j);
                int count = __builtin_popcount(possible);
                
                if (count == 1) {
                    // 找到唯一可能的数字
                    int value = 0;
                    for (int k = 0; k < 9; k++) {
                        if (possible & (1 << k)) {
                            value = k + 1;
                            break;
                        }
                    }
                    
                    hint.row = i;
                    hint.col = j;
                    hint.value = value;
                    hint.type = HintType::ONLY_POSSIBILITY;
                    hint.description = "该位置只能填入数字 " + std::to_string(value);
                    return hint;
                }
            }
        }
    }
    
    // 寻找在某一行、列或宫中只能出现在一个位置的数字（摒除法）
    // 检查每一行
    for (int i = 0; i < 9; i++) {
        for (int num = 1; num <= 9; num++) {
            if (!(rows[i] & (1 << (num - 1)))) {
                int count = 0;
                int col = -1;
                
                for (int j = 0; j < 9; j++) {
                    if (grid[i * 9 + j] == 0) {
                        int boxIndex = getBoxIndex(i, j);
                        if (!(cols[j] & (1 << (num - 1))) && !(boxes[boxIndex] & (1 << (num - 1)))) {
                            count++;
                            col = j;
                        }
                    }
                }
                
                if (count == 1) {
                    hint.row = i;
                    hint.col = col;
                    hint.value = num;
                    hint.type = HintType::ELIMINATION;
                    hint.description = "行 " + std::to_string(i + 1) + " 中数字 " + std::to_string(num) + " 只能放在此位置";
                    return hint;
                }
            }
        }
    }
    
    // 检查每一列
    for (int j = 0; j < 9; j++) {
        for (int num = 1; num <= 9; num++) {
            if (!(cols[j] & (1 << (num - 1)))) {
                int count = 0;
                int row = -1;
                
                for (int i = 0; i < 9; i++) {
                    if (grid[i * 9 + j] == 0) {
                        int boxIndex = getBoxIndex(i, j);
                        if (!(rows[i] & (1 << (num - 1))) && !(boxes[boxIndex] & (1 << (num - 1)))) {
                            count++;
                            row = i;
                        }
                    }
                }
                
                if (count == 1) {
                    hint.row = row;
                    hint.col = j;
                    hint.value = num;
                    hint.type = HintType::ELIMINATION;
                    hint.description = "列 " + std::to_string(j + 1) + " 中数字 " + std::to_string(num) + " 只能放在此位置";
                    return hint;
                }
            }
        }
    }
    
    // 检查每一宫
    for (int box = 0; box < 9; box++) {
        for (int num = 1; num <= 9; num++) {
            if (!(boxes[box] & (1 << (num - 1)))) {
                int count = 0;
                int row = -1;
                int col = -1;
                
                int boxRow = (box / 3) * 3;
                int boxCol = (box % 3) * 3;
                
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        int r = boxRow + i;
                        int c = boxCol + j;
                        
                        if (grid[r * 9 + c] == 0) {
                            if (!(rows[r] & (1 << (num - 1))) && !(cols[c] & (1 << (num - 1)))) {
                                count++;
                                row = r;
                                col = c;
                            }
                        }
                    }
                }
                
                if (count == 1) {
                    hint.row = row;
                    hint.col = col;
                    hint.value = num;
                    hint.type = HintType::HIDDEN_SINGLE;
                    hint.description = "宫 " + std::to_string(box + 1) + " 中数字 " + std::to_string(num) + " 只能放在此位置";
                    return hint;
                }
            }
        }
    }
    
    return hint;
}

// 获取数独难度
SudokuEngine::Difficulty SudokuEngine::getDifficulty() const {
    return currentDifficulty;
}

// 获取数独字符串表示
std::string SudokuEngine::toString() const {
    std::string result;
    for (int value : grid) {
        result += (value == 0 ? '.' : static_cast<char>('0' + value));
    }
    return result;
}

// 获取空格数量
int SudokuEngine::getEmptyCount() const {
    int count = 0;
    for (int value : grid) {
        if (value == 0) {
            count++;
        }
    }
    return count;
}

// 更新位掩码
void SudokuEngine::updateMask(int row, int col, int value, bool isSet) {
    unsigned short mask = 1 << (value - 1);
    int boxIndex = getBoxIndex(row, col);
    
    if (isSet) {
        rows[row] |= mask;
        cols[col] |= mask;
        boxes[boxIndex] |= mask;
    } else {
        rows[row] &= ~mask;
        cols[col] &= ~mask;
        boxes[boxIndex] &= ~mask;
    }
}

// 检查在指定位置放置数字是否有效
bool SudokuEngine::isValidMove(int row, int col, int value) const {
    if (value < 1 || value > 9) {
        return false;
    }
    
    unsigned short mask = 1 << (value - 1);
    int boxIndex = getBoxIndex(row, col);
    
    return !(rows[row] & mask) && !(cols[col] & mask) && !(boxes[boxIndex] & mask);
}

// 获取宫格索引
int SudokuEngine::getBoxIndex(int row, int col) const {
    return (row / 3) * 3 + (col / 3);
}

// 回溯法解题的递归实现
bool SudokuEngine::solveBacktrackingImpl() {
    // 寻找空格
    int emptyRow = -1;
    int emptyCol = -1;
    bool isEmpty = false;
    
    for (int i = 0; i < 9 && !isEmpty; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid[i * 9 + j] == 0) {
                emptyRow = i;
                emptyCol = j;
                isEmpty = true;
                break;
            }
        }
    }
    
    // 如果没有空格，数独已完成
    if (!isEmpty) {
        return true;
    }
    
    // 尝试填入1-9
    for (int num = 1; num <= 9; num++) {
        if (isValidMove(emptyRow, emptyCol, num)) {
            // 尝试填入数字
            grid[emptyRow * 9 + emptyCol] = num;
            updateMask(emptyRow, emptyCol, num, true);
            
            // 递归求解
            if (solveBacktrackingImpl()) {
                return true;
            }
            
            // 回溯
            updateMask(emptyRow, emptyCol, num, false);
            grid[emptyRow * 9 + emptyCol] = 0;
        }
    }
    
    return false;
}

// 生成完整的终盘
void SudokuEngine::generateCompleteGrid() {
    clear();
    
    // 使用回溯法生成随机终盘
    // 首先随机填充对角线的三个宫，这样可以减少冲突
    for (int box = 0; box < 9; box += 4) {  // 0, 4, 8 是对角线上的三个宫
        std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        shuffleNumbers(numbers);
        
        int boxRow = (box / 3) * 3;
        int boxCol = (box % 3) * 3;
        
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int r = boxRow + i;
                int c = boxCol + j;
                int value = numbers[i * 3 + j];
                
                grid[r * 9 + c] = value;
                updateMask(r, c, value, true);
            }
        }
    }
    
    // 填充剩余格子
    solveBacktrackingImpl();
    
    // 随机打乱数独以增加变化
    // 1. 随机交换两行（同一三行组内）
    for (int i = 0; i < 3; i++) {
        int group = i * 3;
        if (rng() % 2 == 0) {
            int row1 = group + (rng() % 3);
            int row2 = group + (rng() % 3);
            if (row1 != row2) {
                // 交换两行
                for (int j = 0; j < 9; j++) {
                    std::swap(grid[row1 * 9 + j], grid[row2 * 9 + j]);
                }
            }
        }
    }
    
    // 2. 随机交换两列（同一三列组内）
    for (int i = 0; i < 3; i++) {
        int group = i * 3;
        if (rng() % 2 == 0) {
            int col1 = group + (rng() % 3);
            int col2 = group + (rng() % 3);
            if (col1 != col2) {
                // 交换两列
                for (int j = 0; j < 9; j++) {
                    std::swap(grid[j * 9 + col1], grid[j * 9 + col2]);
                }
            }
        }
    }
    
    // 3. 随机交换三行组
    if (rng() % 2 == 0) {
        int group1 = (rng() % 3) * 3;
        int group2 = (rng() % 3) * 3;
        if (group1 != group2) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 9; j++) {
                    std::swap(grid[(group1 + i) * 9 + j], grid[(group2 + i) * 9 + j]);
                }
            }
        }
    }
    
    // 4. 随机交换三列组
    if (rng() % 2 == 0) {
        int group1 = (rng() % 3) * 3;
        int group2 = (rng() % 3) * 3;
        if (group1 != group2) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 9; j++) {
                    std::swap(grid[j * 9 + (group1 + i)], grid[j * 9 + (group2 + i)]);
                }
            }
        }
    }
    
    // 重新计算位掩码
    rows.assign(9, 0);
    cols.assign(9, 0);
    boxes.assign(9, 0);
    
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int value = grid[i * 9 + j];
            if (value != 0) {
                updateMask(i, j, value, true);
            }
        }
    }
}

// 使用洗牌算法生成随机排列
void SudokuEngine::shuffleNumbers(std::vector<int>& numbers) {
    std::shuffle(numbers.begin(), numbers.end(), rng);
}

// 挖洞生成题目
void SudokuEngine::digHoles(int count) {
    std::vector<int> positions;
    for (int i = 0; i < 81; i++) {
        positions.push_back(i);
    }
    
    shuffleNumbers(positions);
    
    int holesDug = 0;
    for (int pos : positions) {
        if (holesDug >= count) {
            break;
        }
        
        int row = pos / 9;
        int col = pos % 9;
        int backup = grid[pos];
        
        // 临时移除数字
        grid[pos] = 0;
        updateMask(row, col, backup, false);
        
        // 检查是否还有唯一解
        if (hasUniqueSolution()) {
            holesDug++;
        } else {
            // 如果解不唯一，恢复数字
            grid[pos] = backup;
            updateMask(row, col, backup, true);
        }
    }
}

// 检查题目是否有唯一解
bool SudokuEngine::hasUniqueSolution() {
    std::vector<int> backupGrid = grid;
    
    // 使用回溯法计算解的数量
    int solutionCount = 0;
    std::function<void()> countSolutions = [&]() {
        int emptyRow = -1;
        int emptyCol = -1;
        bool isEmpty = false;
        
        for (int i = 0; i < 9 && !isEmpty; i++) {
            for (int j = 0; j < 9; j++) {
                if (grid[i * 9 + j] == 0) {
                    emptyRow = i;
                    emptyCol = j;
                    isEmpty = true;
                    break;
                }
            }
        }
        
        if (!isEmpty) {
            solutionCount++;
            return;
        }
        
        for (int num = 1; num <= 9; num++) {
            if (isValidMove(emptyRow, emptyCol, num)) {
                grid[emptyRow * 9 + emptyCol] = num;
                updateMask(emptyRow, emptyCol, num, true);
                
                countSolutions();
                
                if (solutionCount > 1) {
                    return;  // 一旦找到超过一个解，立即返回
                }
                
                updateMask(emptyRow, emptyCol, num, false);
                grid[emptyRow * 9 + emptyCol] = 0;
            }
        }
    };
    
    countSolutions();
    
    // 恢复原始状态
    grid = backupGrid;
    
    // 重新计算位掩码
    rows.assign(9, 0);
    cols.assign(9, 0);
    boxes.assign(9, 0);
    
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            int value = grid[i * 9 + j];
            if (value != 0) {
                updateMask(i, j, value, true);
            }
        }
    }
    
    return solutionCount == 1;
}

// 计算数独难度
SudokuEngine::Difficulty SudokuEngine::calculateDifficulty() const {
    int emptyCount = getEmptyCount();
    
    if (emptyCount <= 45) {
        return Difficulty::EASY;
    } else if (emptyCount <= 53) {
        return Difficulty::MEDIUM;
    } else {
        return Difficulty::HARD;
    }
}

// DLXNode构造函数
SudokuEngine::DLXNode::DLXNode() : left(this), right(this), up(this), down(this), 
                                  colHeader(nullptr), row(-1), col(-1), count(0) {}

// DLX算法实现
bool SudokuEngine::solveDLXImpl() {
    dlxSolutions.clear();
    return searchDLX(0);
}

// 构建DLX矩阵
void SudokuEngine::buildDLXMatrix() {
    // 数独DLX矩阵共有324列（9*9*4）
    // 分别代表：行-列约束、行-数字约束、列-数字约束、宫-数字约束
    const int COLS = 324;
    
    // 创建列头节点
    dlxRoot = new DLXNode();
    dlxNodes.push_back(dlxRoot);
    
    std::vector<DLXNode*> colHeaders;
    for (int i = 0; i < COLS; i++) {
        DLXNode* colHeader = new DLXNode();
        colHeader->col = i;
        colHeader->count = 0;
        
        // 链接到列头链表
        colHeader->right = dlxRoot;
        colHeader->left = dlxRoot->left;
        dlxRoot->left->right = colHeader;
        dlxRoot->left = colHeader;
        
        colHeaders.push_back(colHeader);
        dlxNodes.push_back(colHeader);
    }
    
    // 为每个可能的数字放置创建一行
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            int currentValue = grid[row * 9 + col];
            
            // 如果格子已经有值，只创建对应值的行
            if (currentValue != 0) {
                int value = currentValue;
                int box = getBoxIndex(row, col);
                
                // 计算四个约束的列索引
                int col1 = row * 9 + col;                   // 行-列约束
                int col2 = 81 + row * 9 + (value - 1);      // 行-数字约束
                int col3 = 162 + col * 9 + (value - 1);     // 列-数字约束
                int col4 = 243 + box * 9 + (value - 1);     // 宫-数字约束
                
                // 创建行节点
                std::vector<DLXNode*> rowNodes;
                for (int c : {col1, col2, col3, col4}) {
                    DLXNode* node = new DLXNode();
                    node->row = row * 81 + col * 9 + (value - 1);
                    node->col = c;
                    node->colHeader = colHeaders[c];
                    
                    rowNodes.push_back(node);
                    dlxNodes.push_back(node);
                    
                    // 更新列计数
                    colHeaders[c]->count++;
                }
                
                // 链接行内节点
                for (size_t i = 0; i < rowNodes.size(); i++) {
                    rowNodes[i]->right = rowNodes[(i + 1) % rowNodes.size()];
                    rowNodes[i]->left = rowNodes[(i + rowNodes.size() - 1) % rowNodes.size()];
                }
                
                // 链接到列
                for (size_t i = 0; i < rowNodes.size(); i++) {
                    DLXNode* node = rowNodes[i];
                    int c = node->col;
                    
                    node->down = colHeaders[c];
                    node->up = colHeaders[c]->up;
                    colHeaders[c]->up->down = node;
                    colHeaders[c]->up = node;
                }
            } else {
                // 否则为每个可能的值创建一行
                for (int value = 1; value <= 9; value++) {
                    if (isValidMove(row, col, value)) {
                        int box = getBoxIndex(row, col);
                        
                        // 计算四个约束的列索引
                        int col1 = row * 9 + col;                   // 行-列约束
                        int col2 = 81 + row * 9 + (value - 1);      // 行-数字约束
                        int col3 = 162 + col * 9 + (value - 1);     // 列-数字约束
                        int col4 = 243 + box * 9 + (value - 1);     // 宫-数字约束
                        
                        // 创建行节点
                        std::vector<DLXNode*> rowNodes;
                        for (int c : {col1, col2, col3, col4}) {
                            DLXNode* node = new DLXNode();
                            node->row = row * 81 + col * 9 + (value - 1);
                            node->col = c;
                            node->colHeader = colHeaders[c];
                            
                            rowNodes.push_back(node);
                            dlxNodes.push_back(node);
                            
                            // 更新列计数
                            colHeaders[c]->count++;
                        }
                        
                        // 链接行内节点
                        for (size_t i = 0; i < rowNodes.size(); i++) {
                            rowNodes[i]->right = rowNodes[(i + 1) % rowNodes.size()];
                            rowNodes[i]->left = rowNodes[(i + rowNodes.size() - 1) % rowNodes.size()];
                        }
                        
                        // 链接到列
                        for (size_t i = 0; i < rowNodes.size(); i++) {
                            DLXNode* node = rowNodes[i];
                            int c = node->col;
                            
                            node->down = colHeaders[c];
                            node->up = colHeaders[c]->up;
                            colHeaders[c]->up->down = node;
                            colHeaders[c]->up = node;
                        }
                    }
                }
            }
        }
    }
}

// 覆盖列
void SudokuEngine::coverColumn(DLXNode* colNode) {
    // 从表头移除该列
    colNode->right->left = colNode->left;
    colNode->left->right = colNode->right;
    
    // 移除该列中的所有行
    for (DLXNode* rowNode = colNode->down; rowNode != colNode; rowNode = rowNode->down) {
        for (DLXNode* node = rowNode->right; node != rowNode; node = node->right) {
            node->up->down = node->down;
            node->down->up = node->up;
            node->colHeader->count--;
        }
    }
}

// 恢复列
void SudokuEngine::uncoverColumn(DLXNode* colNode) {
    // 恢复该列中的所有行
    for (DLXNode* rowNode = colNode->up; rowNode != colNode; rowNode = rowNode->up) {
        for (DLXNode* node = rowNode->left; node != rowNode; node = node->left) {
            node->colHeader->count++;
            node->up->down = node;
            node->down->up = node;
        }
    }
    
    // 恢复该列到表头
    colNode->right->left = colNode;
    colNode->left->right = colNode;
}

// DLX搜索
bool SudokuEngine::searchDLX(int k) {
    if (dlxRoot->right == dlxRoot) {
        // 找到解，更新数独
        for (const auto& solution : dlxSolutions) {
            int row = solution[0] / 81;
            int col = (solution[0] % 81) / 9;
            int value = (solution[0] % 9) + 1;
            grid[row * 9 + col] = value;
        }
        return true;
    }
    
    // 选择列头计数最小的列（启发式）
    DLXNode* minCol = nullptr;
    int minCount = 1000;
    
    for (DLXNode* colNode = dlxRoot->right; colNode != dlxRoot; colNode = colNode->right) {
        if (colNode->count < minCount) {
            minCount = colNode->count;
            minCol = colNode;
        }
    }
    
    if (minCount == 0) {
        return false;
    }
    
    coverColumn(minCol);
    
    for (DLXNode* rowNode = minCol->down; rowNode != minCol; rowNode = rowNode->down) {
        dlxSolutions.push_back({rowNode->row});
        
        for (DLXNode* node = rowNode->right; node != rowNode; node = node->right) {
            coverColumn(node->colHeader);
        }
        
        if (searchDLX(k + 1)) {
            return true;
        }
        
        dlxSolutions.pop_back();
        
        for (DLXNode* node = rowNode->left; node != rowNode; node = node->left) {
            uncoverColumn(node->colHeader);
        }
    }
    
    uncoverColumn(minCol);
    return false;
}

// 清理DLX数据结构
void SudokuEngine::cleanupDLX() {
    for (DLXNode* node : dlxNodes) {
        delete node;
    }
    dlxNodes.clear();
    dlxRoot = nullptr;
    dlxSolutions.clear();
}