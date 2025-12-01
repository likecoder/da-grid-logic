#include "SudokuEngine.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <chrono>
#include <functional>

SudokuEngine::SudokuEngine() : difficultyLevel(1) {
    std::random_device rd;
    rng.seed(rd());
    reset();
}

void SudokuEngine::reset() {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = EMPTY;
            solution[i][j] = EMPTY;
        }
    }
    difficultyLevel = 1;
}

void SudokuEngine::printSolution() const {
    std::cout << "数独解：\n";
    std::cout << "┌─────────┬─────────┬─────────┐\n";
    
    for (int i = 0; i < SIZE; ++i) {
        std::cout << "│";
        
        for (int j = 0; j < SIZE; ++j) {
            if (solution[i][j] == EMPTY) {
                std::cout << " . ";
            } else {
                std::cout << " " << solution[i][j] << " ";
            }
            
            if ((j + 1) % SUB_SIZE == 0) {
                std::cout << "│";
            }
        }
        
        std::cout << "\n";
        
        if ((i + 1) % SUB_SIZE == 0 && i != SIZE - 1) {
            std::cout << "├─────────┼─────────┼─────────┤\n";
        }
    }
    
    std::cout << "└─────────┴─────────┴─────────┘\n";
}

const std::array<std::array<int, SudokuEngine::SIZE>, SudokuEngine::SIZE>& SudokuEngine::getSolution() const {
    return solution;
}

bool SudokuEngine::parseInput(const std::string& input) {
    if (input.length() != SIZE * SIZE) return false;
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            char c = input[i * SIZE + j];
            if (c >= '1' && c <= '9') {
                board[i][j] = c - '0';
            } else if (c == '.') {
                board[i][j] = EMPTY;
            } else {
                return false;
            }
        }
    }
    return true;
}

bool SudokuEngine::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    
    std::string line;
    int row = 0;
    
    while (std::getline(file, line) && row < SIZE) {
        // 移除空格和其他非数字字符
        line.erase(std::remove_if(line.begin(), line.end(), 
            [](char c) { return !std::isdigit(c) && c != '.'; }), 
            line.end());
        
        if (line.length() >= SIZE) {
            for (int col = 0; col < SIZE; ++col) {
                char c = line[col];
                if (c >= '1' && c <= '9') {
                    board[row][col] = c - '0';
                } else if (c == '.') {
                    board[row][col] = EMPTY;
                } else {
                    board[row][col] = EMPTY;
                }
            }
            row++;
        }
    }
    
    file.close();
    return row == SIZE;
}

void SudokuEngine::printBoard() const {
    std::cout << "┌─────────┬─────────┬─────────┐\n";
    
    for (int i = 0; i < SIZE; ++i) {
        std::cout << "│";
        
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                std::cout << " . ";
            } else {
                std::cout << " " << board[i][j] << " ";
            }
            
            if ((j + 1) % SUB_SIZE == 0) {
                std::cout << "│";
            }
        }
        
        std::cout << "\n";
        
        if ((i + 1) % SUB_SIZE == 0 && i != SIZE - 1) {
            std::cout << "├─────────┼─────────┼─────────┤\n";
        }
    }
    
    std::cout << "└─────────┴─────────┴─────────┘\n";
}

void SudokuEngine::setCell(int row, int col, int value) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        if (value >= 0 && value <= SIZE) {
            board[row][col] = value;
        }
    }
}

int SudokuEngine::getCell(int row, int col) const {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        return board[row][col];
    }
    return -1;
}

int SudokuEngine::getBoxIndex(int row, int col) const {
    return (row / SUB_SIZE) * SUB_SIZE + (col / SUB_SIZE);
}

bool SudokuEngine::isValid(int row, int col, int value) const {
    // 检查行
    for (int j = 0; j < SIZE; ++j) {
        if (board[row][j] == value) {
            return false;
        }
    }
    
    // 检查列
    for (int i = 0; i < SIZE; ++i) {
        if (board[i][col] == value) {
            return false;
        }
    }
    
    // 检查宫格
    int boxRow = (row / SUB_SIZE) * SUB_SIZE;
    int boxCol = (col / SUB_SIZE) * SUB_SIZE;
    
    for (int i = 0; i < SUB_SIZE; ++i) {
        for (int j = 0; j < SUB_SIZE; ++j) {
            if (board[boxRow + i][boxCol + j] == value) {
                return false;
            }
        }
    }
    
    return true;
}

void SudokuEngine::initBitmask(std::array<int, SIZE>& rows, std::array<int, SIZE>& cols, std::array<int, SIZE>& boxes) {
    for (int i = 0; i < SIZE; ++i) {
        rows[i] = 0;
        cols[i] = 0;
        boxes[i] = 0;
    }
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != EMPTY) {
                int bit = 1 << (board[i][j] - 1);
                rows[i] |= bit;
                cols[j] |= bit;
                boxes[getBoxIndex(i, j)] |= bit;
            }
        }
    }
}

int SudokuEngine::getPossibleValues(int row, int col, const std::array<int, SIZE>& rows, const std::array<int, SIZE>& cols, const std::array<int, SIZE>& boxes) const {
    int used = rows[row] | cols[col] | boxes[getBoxIndex(row, col)];
    return ~used & ((1 << SIZE) - 1);
}

bool SudokuEngine::backtrack() {
    std::array<int, SIZE> rows, cols, boxes;
    initBitmask(rows, cols, boxes);
    
    int minRow = -1, minCol = -1;
    int minPossibilities = SIZE + 1;
    
    // 找到可能性最少的空格
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                int possibilities = getPossibleValues(i, j, rows, cols, boxes);
                int count = __builtin_popcount(possibilities);
                
                if (count == 0) {
                    return false; // 无解
                }
                
                if (count < minPossibilities) {
                    minPossibilities = count;
                    minRow = i;
                    minCol = j;
                }
            }
        }
    }
    
    if (minRow == -1) {
        // 找到解
        for (int i = 0; i < SIZE; ++i) {
            for (int j = 0; j < SIZE; ++j) {
                solution[i][j] = board[i][j];
            }
        }
        return true;
    }
    
    int possibilities = getPossibleValues(minRow, minCol, rows, cols, boxes);
    
    // 尝试所有可能的值
    for (int bit = 0; bit < SIZE; ++bit) {
        if (possibilities & (1 << bit)) {
            int value = bit + 1;
            
            // 放置数字
            board[minRow][minCol] = value;
            
            // 递归尝试
            if (backtrack()) {
                return true;
            }
            
            // 回溯
            board[minRow][minCol] = EMPTY;
        }
    }
    
    return false;
}

bool SudokuEngine::solveBacktracking() {
    // 保存原始盘面
    std::array<std::array<int, SIZE>, SIZE> original = board;
    
    bool solved = backtrack();
    
    if (solved) {
        // 恢复原始盘面
        board = original;
    }
    
    return solved;
}

// DLX算法实现
void SudokuEngine::dlxCover(DLXNode* col) {
    col->right->left = col->left;
    col->left->right = col->right;
    
    for (DLXNode* node = col->down; node != col; node = node->down) {
        for (DLXNode* rowNode = node->right; rowNode != node; rowNode = rowNode->right) {
            rowNode->down->up = rowNode->up;
            rowNode->up->down = rowNode->down;
            rowNode->column->size--;
        }
    }
}

void SudokuEngine::dlxUncover(DLXNode* col) {
    for (DLXNode* node = col->up; node != col; node = node->up) {
        for (DLXNode* rowNode = node->left; rowNode != node; rowNode = rowNode->left) {
            rowNode->column->size++;
            rowNode->down->up = rowNode;
            rowNode->up->down = rowNode;
        }
    }
    
    col->right->left = col;
    col->left->right = col;
}

bool SudokuEngine::dlxSearch(int k, std::vector<int>& solution) {
    if (dlxRoot->right == dlxRoot) {
        // 找到解
        for (int row : solution) {
            int i = row / (SIZE * SIZE);
            int j = (row % (SIZE * SIZE)) / SIZE;
            int val = (row % (SIZE * SIZE)) % SIZE + 1;
            this->solution[i][j] = val;
        }
        return true;
    }
    
    // 选择列数最少的列
    DLXNode* col = nullptr;
    int minSize = SIZE * SIZE + 1;
    
    for (DLXNode* node = dlxRoot->right; node != dlxRoot; node = node->right) {
        if (node->size < minSize) {
            minSize = node->size;
            col = node;
        }
    }
    
    dlxCover(col);
    
    for (DLXNode* node = col->down; node != col; node = node->down) {
        solution.push_back(node->row);
        
        for (DLXNode* rowNode = node->right; rowNode != node; rowNode = rowNode->right) {
            dlxCover(rowNode->column);
        }
        
        if (dlxSearch(k + 1, solution)) {
            return true;
        }
        
        solution.pop_back();
        
        for (DLXNode* rowNode = node->left; rowNode != node; rowNode = rowNode->left) {
            dlxUncover(rowNode->column);
        }
    }
    
    dlxUncover(col);
    return false;
}

void SudokuEngine::buildDLXMatrix() {
    const int ROWS = SIZE * SIZE * SIZE;
    const int COLS = 4 * SIZE * SIZE;
    
    dlxMatrix.assign(ROWS, std::vector<int>(COLS, 0));
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            for (int k = 0; k < SIZE; ++k) {
                int row = i * SIZE * SIZE + j * SIZE + k;
                
                // 约束1: 每个单元格有且仅有一个数字
                int col1 = i * SIZE + j;
                dlxMatrix[row][col1] = 1;
                
                // 约束2: 每行每个数字出现一次
                int col2 = SIZE * SIZE + i * SIZE + k;
                dlxMatrix[row][col2] = 1;
                
                // 约束3: 每列每个数字出现一次
                int col3 = 2 * SIZE * SIZE + j * SIZE + k;
                dlxMatrix[row][col3] = 1;
                
                // 约束4: 每宫每个数字出现一次
                int box = (i / SUB_SIZE) * SUB_SIZE + (j / SUB_SIZE);
                int col4 = 3 * SIZE * SIZE + box * SIZE + k;
                dlxMatrix[row][col4] = 1;
            }
        }
    }
    
    // 根据当前盘面设置初始值
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != EMPTY) {
                int k = board[i][j] - 1;
                int row = i * SIZE * SIZE + j * SIZE + k;
                
                // 覆盖对应的列
                for (int c = 0; c < COLS; ++c) {
                    if (dlxMatrix[row][c] == 1) {
                        // 这里需要在DLX结构中处理，暂时标记
                    }
                }
            }
        }
    }
}

bool SudokuEngine::solveDLX() {
    buildDLXMatrix();
    
    const int COLS = 4 * SIZE * SIZE;
    
    // 初始化DLX结构
    dlxRoot = new DLXNode();
    dlxColumns.clear();
    
    for (int i = 0; i < COLS; ++i) {
        DLXNode* col = new DLXNode();
        col->left = dlxRoot->left;
        col->right = dlxRoot;
        dlxRoot->left->right = col;
        dlxRoot->left = col;
        dlxColumns.push_back(col);
    }
    
    // 添加行
    for (int i = 0; i < dlxMatrix.size(); ++i) {
        DLXNode* prev = nullptr;
        
        for (int j = 0; j < COLS; ++j) {
            if (dlxMatrix[i][j] == 1) {
                DLXNode* node = new DLXNode();
                node->row = i;
                node->column = dlxColumns[j];
                
                if (prev == nullptr) {
                    prev = node;
                }
                
                // 连接左右
                node->left = prev->left;
                node->right = prev;
                prev->left->right = node;
                prev->left = node;
                
                // 连接上下
                node->up = dlxColumns[j]->up;
                node->down = dlxColumns[j];
                dlxColumns[j]->up->down = node;
                dlxColumns[j]->up = node;
                
                dlxColumns[j]->size++;
            }
        }
    }
    
    // 覆盖已知值对应的行
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != EMPTY) {
                int k = board[i][j] - 1;
                int rowIndex = i * SIZE * SIZE + j * SIZE + k;
                
                // 找到对应的行节点
                for (int c = 0; c < COLS; ++c) {
                    if (dlxMatrix[rowIndex][c] == 1) {
                        DLXNode* colNode = dlxColumns[c];
                        
                        for (DLXNode* node = colNode->down; node != colNode; node = node->down) {
                            if (node->row == rowIndex) {
                                // 覆盖行中的所有列
                                for (DLXNode* rowNode = node->right; rowNode != node; rowNode = rowNode->right) {
                                    dlxCover(rowNode->column);
                                }
                                dlxCover(node->column);
                                
                                // 将节点添加到解中
                                std::vector<int> tempSol;
                                tempSol.push_back(node->row);
                                
                                // 继续搜索
                                std::vector<int> solution;
                                bool found = dlxSearch(1, solution);
                                
                                // 清理内存
                                // 这里简化处理，实际应该遍历所有节点并删除
                                delete dlxRoot;
                                for (auto col : dlxColumns) {
                                    delete col;
                                }
                                
                                return found;
                            }
                        }
                    }
                }
            }
        }
    }
    
    // 如果没有已知值，直接搜索
    std::vector<int> solution;
    bool found = dlxSearch(0, solution);
    
    // 清理内存
    delete dlxRoot;
    for (auto col : dlxColumns) {
        delete col;
    }
    
    return found;
}

int SudokuEngine::countSolutions() {
    // 简化实现，使用回溯法计数
    std::array<std::array<int, SIZE>, SIZE> original = board;
    int count = 0;
    
    std::function<void()> backtrackCount = [&]() {
        std::array<int, SIZE> rows, cols, boxes;
        initBitmask(rows, cols, boxes);
        
        int minRow = -1, minCol = -1;
        int minPossibilities = SIZE + 1;
        
        for (int i = 0; i < SIZE; ++i) {
            for (int j = 0; j < SIZE; ++j) {
                if (board[i][j] == EMPTY) {
                    int possibilities = getPossibleValues(i, j, rows, cols, boxes);
                    int cnt = __builtin_popcount(possibilities);
                    
                    if (cnt == 0) {
                        return;
                    }
                    
                    if (cnt < minPossibilities) {
                        minPossibilities = cnt;
                        minRow = i;
                        minCol = j;
                    }
                }
            }
        }
        
        if (minRow == -1) {
            count++;
            return;
        }
        
        int possibilities = getPossibleValues(minRow, minCol, rows, cols, boxes);
        
        for (int bit = 0; bit < SIZE; ++bit) {
            if (possibilities & (1 << bit)) {
                int value = bit + 1;
                board[minRow][minCol] = value;
                backtrackCount();
                board[minRow][minCol] = EMPTY;
                
                if (count >= 2) {
                    return; // 只需要知道是否唯一解
                }
            }
        }
    };
    
    backtrackCount();
    board = original;
    return count;
}

void SudokuEngine::shuffleArray(std::array<int, SIZE>& arr) {
    std::shuffle(arr.begin(), arr.end(), rng);
}

void SudokuEngine::generateFullBoard() {
    // 初始化空盘面
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            board[i][j] = EMPTY;
        }
    }
    
    // 填充对角线的宫格以加快生成速度
    for (int i = 0; i < SIZE; i += SUB_SIZE) {
        std::array<int, SIZE> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        shuffleArray(nums);
        
        for (int row = 0; row < SUB_SIZE; ++row) {
            for (int col = 0; col < SUB_SIZE; ++col) {
                board[i + row][i + col] = nums[row * SUB_SIZE + col];
            }
        }
    }
    
    // 使用回溯法填充剩余部分
    backtrack();
    
    // 保存完整的终盘
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            solution[i][j] = board[i][j];
        }
    }
}

bool SudokuEngine::removeCells(int count) {
    std::vector<std::pair<int, int>> cells;
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            cells.emplace_back(i, j);
        }
    }
    
    // 随机打乱单元格顺序
    std::shuffle(cells.begin(), cells.end(), rng);
    
    int removed = 0;
    
    for (auto& cell : cells) {
        int row = cell.first;
        int col = cell.second;
        
        int backup = board[row][col];
        board[row][col] = EMPTY;
        
        // 检查是否还有唯一解
        int solutions = countSolutions();
        
        if (solutions != 1) {
            // 不是唯一解，恢复数字
            board[row][col] = backup;
        } else {
            removed++;
            
            if (removed >= count) {
                break;
            }
        }
    }
    
    return removed >= count;
}

int SudokuEngine::calculateDifficulty() {
    int emptyCells = 0;
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                emptyCells++;
            }
        }
    }
    
    if (emptyCells <= 30) {
        return 1; // 简单
    } else if (emptyCells <= 45) {
        return 2; // 中等
    } else {
        return 3; // 困难
    }
}

void SudokuEngine::generatePuzzle(int difficulty) {
    generateFullBoard();
    
    int targetEmptyCells = 0;
    
    switch (difficulty) {
        case 1: // 简单
            targetEmptyCells = 30;
            break;
        case 2: // 中等
            targetEmptyCells = 45;
            break;
        case 3: // 困难
            targetEmptyCells = 55;
            break;
        default:
            targetEmptyCells = 30;
    }
    
    removeCells(targetEmptyCells);
    difficultyLevel = calculateDifficulty();
}

int SudokuEngine::getDifficulty() const {
    return difficultyLevel;
}

bool SudokuEngine::findNakedSingle(int& row, int& col, int& value) {
    std::array<int, SIZE> rows, cols, boxes;
    initBitmask(rows, cols, boxes);
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                int possibilities = getPossibleValues(i, j, rows, cols, boxes);
                
                if (__builtin_popcount(possibilities) == 1) {
                    row = i;
                    col = j;
                    value = __builtin_ctz(possibilities) + 1;
                    return true;
                }
            }
        }
    }
    
    return false;
}

bool SudokuEngine::findHiddenSingle(int& row, int& col, int& value) {
    std::array<int, SIZE> rows, cols, boxes;
    initBitmask(rows, cols, boxes);
    
    // 检查每行的隐藏唯一数
    for (int i = 0; i < SIZE; ++i) {
        std::array<int, SIZE + 1> count = {0};
        std::array<std::pair<int, int>, SIZE + 1> pos = {std::make_pair(-1, -1)};
        
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                int possibilities = getPossibleValues(i, j, rows, cols, boxes);
                
                for (int k = 0; k < SIZE; ++k) {
                    if (possibilities & (1 << k)) {
                        int num = k + 1;
                        count[num]++;
                        pos[num] = std::make_pair(i, j);
                    }
                }
            }
        }
        
        for (int num = 1; num <= SIZE; ++num) {
            if (count[num] == 1) {
                row = pos[num].first;
                col = pos[num].second;
                value = num;
                return true;
            }
        }
    }
    
    // 检查每列的隐藏唯一数
    for (int j = 0; j < SIZE; ++j) {
        std::array<int, SIZE + 1> count = {0};
        std::array<std::pair<int, int>, SIZE + 1> pos = {std::make_pair(-1, -1)};
        
        for (int i = 0; i < SIZE; ++i) {
            if (board[i][j] == EMPTY) {
                int possibilities = getPossibleValues(i, j, rows, cols, boxes);
                
                for (int k = 0; k < SIZE; ++k) {
                    if (possibilities & (1 << k)) {
                        int num = k + 1;
                        count[num]++;
                        pos[num] = std::make_pair(i, j);
                    }
                }
            }
        }
        
        for (int num = 1; num <= SIZE; ++num) {
            if (count[num] == 1) {
                row = pos[num].first;
                col = pos[num].second;
                value = num;
                return true;
            }
        }
    }
    
    // 检查每宫的隐藏唯一数
    for (int box = 0; box < SIZE; ++box) {
        std::array<int, SIZE + 1> count = {0};
        std::array<std::pair<int, int>, SIZE + 1> pos = {std::make_pair(-1, -1)};
        
        int startRow = (box / SUB_SIZE) * SUB_SIZE;
        int startCol = (box % SUB_SIZE) * SUB_SIZE;
        
        for (int i = 0; i < SUB_SIZE; ++i) {
            for (int j = 0; j < SUB_SIZE; ++j) {
                int row = startRow + i;
                int col = startCol + j;
                
                if (board[row][col] == EMPTY) {
                    int possibilities = getPossibleValues(row, col, rows, cols, boxes);
                    
                    for (int k = 0; k < SIZE; ++k) {
                        if (possibilities & (1 << k)) {
                            int num = k + 1;
                            count[num]++;
                            pos[num] = std::make_pair(row, col);
                        }
                    }
                }
            }
        }
        
        for (int num = 1; num <= SIZE; ++num) {
            if (count[num] == 1) {
                row = pos[num].first;
                col = pos[num].second;
                value = num;
                return true;
            }
        }
    }
    
    return false;
}

bool SudokuEngine::getHint(int& row, int& col, int& value) {
    // 首先尝试找到唯余法（Naked Single）
    if (findNakedSingle(row, col, value)) {
        return true;
    }
    
    // 如果没有找到，尝试找到摒除法（Hidden Single）
    if (findHiddenSingle(row, col, value)) {
        return true;
    }
    
    // 如果都没有找到，返回false
    return false;
}
