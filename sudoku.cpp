#include "sudoku.h"
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>

Sudoku::Sudoku() {
    board.fill({0});
    rows.fill(0);
    cols.fill(0);
    boxes.fill(0);
    
    std::random_device rd;
    rng.seed(rd());
}

Sudoku::Sudoku(const std::string& str) {
    board.fill({0});
    rows.fill(0);
    cols.fill(0);
    boxes.fill(0);
    
    std::random_device rd;
    rng.seed(rd());
    
    int index = 0;
    for (int i = 0; i < SIZE && index < str.size(); ++i) {
        for (int j = 0; j < SIZE && index < str.size(); ++j) {
            char c = str[index++];
            if (c >= '1' && c <= '9') {
                int value = c - '0';
                board[i][j] = value;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
    
    initializeBitmasks();
}

Sudoku::Sudoku(const std::array<std::array<int, SIZE>, SIZE>& board) : board(board) {
    rows.fill(0);
    cols.fill(0);
    boxes.fill(0);
    
    std::random_device rd;
    rng.seed(rd());
    
    initializeBitmasks();
}

void Sudoku::initializeBitmasks() {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            int value = board[i][j];
            if (value != EMPTY) {
                int mask = 1 << (value - 1);
                rows[i] |= mask;
                cols[j] |= mask;
                int boxIndex = (i / BOX_SIZE) * BOX_SIZE + (j / BOX_SIZE);
                boxes[boxIndex] |= mask;
            }
        }
    }
}

bool Sudoku::isValidMove(int row, int col, int value) const {
    if (value < 1 || value > SIZE) return false;
    
    int mask = 1 << (value - 1);
    int boxIndex = (row / BOX_SIZE) * BOX_SIZE + (col / BOX_SIZE);
    
    return !(rows[row] & mask) && !(cols[col] & mask) && !(boxes[boxIndex] & mask);
}

bool Sudoku::solveBacktrack() {
    auto emptyCells = getEmptyCells();
    if (emptyCells.empty()) return true;
    
    int row = emptyCells[0].first;
    int col = emptyCells[0].second;
    
    for (int value = 1; value <= SIZE; ++value) {
        if (isValidMove(row, col, value)) {
            int mask = 1 << (value - 1);
            int boxIndex = (row / BOX_SIZE) * BOX_SIZE + (col / BOX_SIZE);
            
            // 放置数字
            board[row][col] = value;
            rows[row] |= mask;
            cols[col] |= mask;
            boxes[boxIndex] |= mask;
            
            if (solveBacktrack()) {
                return true;
            }
            
            // 回溯
            board[row][col] = EMPTY;
            rows[row] &= ~mask;
            cols[col] &= ~mask;
            boxes[boxIndex] &= ~mask;
        }
    }
    
    return false;
}

void Sudoku::buildDLX() {
    const int COLS = 4 * SIZE * SIZE;
    
    // 创建列头节点
    headerNodes.resize(COLS + 1);
    root = new Node();
    root->left = root;
    root->right = root;
    
    for (int i = 0; i < COLS; ++i) {
        headerNodes[i] = new Node();
        headerNodes[i]->col = i;
        headerNodes[i]->size = 0;
        headerNodes[i]->up = headerNodes[i];
        headerNodes[i]->down = headerNodes[i];
        
        // 插入到列头链表
        Node* last = root->left;
        last->right = headerNodes[i];
        headerNodes[i]->left = last;
        headerNodes[i]->right = root;
        root->left = headerNodes[i];
    }
    
    dlxRows.clear();
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            int currentValue = board[i][j];
            if (currentValue != EMPTY) {
                // 已经有数字的单元格，只创建一行
                int k = currentValue;
                std::vector<int> cols;
                
                // 行-列约束
                cols.push_back(i * SIZE + j);
                // 行-数字约束
                cols.push_back(SIZE * SIZE + i * SIZE + (k - 1));
                // 列-数字约束
                cols.push_back(2 * SIZE * SIZE + j * SIZE + (k - 1));
                // 宫-数字约束
                int box = (i / BOX_SIZE) * BOX_SIZE + (j / BOX_SIZE);
                cols.push_back(3 * SIZE * SIZE + box * SIZE + (k - 1));
                
                dlxRows.push_back(std::vector<Node*>());
                dlxRows.back().resize(cols.size());
                for (int c = 0; c < cols.size(); ++c) {
                    Node* node = new Node();
                    node->row = dlxRows.size() - 1;
                    node->col = cols[c];
                    node->column = headerNodes[cols[c]];
                    
                    // 插入到列链表
                    Node* last = headerNodes[cols[c]]->up;
                    last->down = node;
                    node->up = last;
                    node->down = headerNodes[cols[c]];
                    headerNodes[cols[c]]->up = node;
                    headerNodes[cols[c]]->size++;
                    
                    // 插入到行链表
                    if (c == 0) {
                        node->left = node;
                        node->right = node;
                    } else {
                        Node* prev = dlxRows.back()[c-1];
                        prev->right = node;
                        node->left = prev;
                        node->right = prev->right;
                        prev->right->left = node;
                    }
                    
                    dlxRows.back()[c] = node;
                }
            } else {
                // 空单元格，创建9行
                for (int k = 1; k <= SIZE; ++k) {
                    std::vector<int> cols;
                    
                    // 行-列约束
                    cols.push_back(i * SIZE + j);
                    // 行-数字约束
                    cols.push_back(SIZE * SIZE + i * SIZE + (k - 1));
                    // 列-数字约束
                    cols.push_back(2 * SIZE * SIZE + j * SIZE + (k - 1));
                    // 宫-数字约束
                    int box = (i / BOX_SIZE) * BOX_SIZE + (j / BOX_SIZE);
                    cols.push_back(3 * SIZE * SIZE + box * SIZE + (k - 1));
                    
                    dlxRows.push_back(std::vector<Node*>());
                    dlxRows.back().resize(cols.size());
                    for (int c = 0; c < cols.size(); ++c) {
                        Node* node = new Node();
                        node->row = dlxRows.size() - 1;
                        node->col = cols[c];
                        node->column = headerNodes[cols[c]];
                        
                        // 插入到列链表
                        Node* last = headerNodes[cols[c]]->up;
                        last->down = node;
                        node->up = last;
                        node->down = headerNodes[cols[c]];
                        headerNodes[cols[c]]->up = node;
                        headerNodes[cols[c]]->size++;
                        
                        // 插入到行链表
                        if (c == 0) {
                            node->left = node;
                            node->right = node;
                        } else {
                            Node* prev = dlxRows.back()[c-1];
                            prev->right = node;
                            node->left = prev;
                            node->right = prev->right;
                            prev->right->left = node;
                        }
                        
                        dlxRows.back()[c] = node;
                    }
                }
            }
        }
    }
}

void Sudoku::cover(Node* colNode) {
    // 从列头链表中移除该列
    colNode->left->right = colNode->right;
    colNode->right->left = colNode->left;
    
    // 遍历该列的所有行
    for (Node* rowNode = colNode->down; rowNode != colNode; rowNode = rowNode->down) {
        // 遍历该行的所有其他列
        for (Node* node = rowNode->right; node != rowNode; node = node->right) {
            // 从列链表中移除该节点
            node->up->down = node->down;
            node->down->up = node->up;
            node->column->size--;
        }
    }
}

void Sudoku::uncover(Node* colNode) {
    // 遍历该列的所有行（反向）
    for (Node* rowNode = colNode->up; rowNode != colNode; rowNode = rowNode->up) {
        // 遍历该行的所有其他列（反向）
        for (Node* node = rowNode->left; node != rowNode; node = node->left) {
            // 将节点放回列链表
            node->column->size++;
            node->up->down = node;
            node->down->up = node;
        }
    }
    
    // 将该列放回列头链表
    colNode->left->right = colNode;
    colNode->right->left = colNode;
}

bool Sudoku::searchDLX(std::vector<int>& solution) {
    if (root->right == root) {
        // 找到解
        // 首先重置盘面
        for (int i = 0; i < SIZE; ++i) {
            for (int j = 0; j < SIZE; ++j) {
                board[i][j] = EMPTY;
            }
        }
        
        // 填充解决方案
        for (int row : solution) {
            // 找到行对应的i, j, k
            // 由于dlxRows的顺序是按照i, j, k排列的，我们需要重新计算
            int index = 0;
            int found = -1;
            for (int i = 0; i < SIZE; ++i) {
                for (int j = 0; j < SIZE; ++j) {
                    int currentValue = board[i][j];
                    if (currentValue != EMPTY) {
                        index++;
                    } else {
                        for (int k = 1; k <= SIZE; ++k) {
                            if (index == row) {
                                found = k;
                                break;
                            }
                            index++;
                        }
                    }
                    if (found != -1) {
                        board[i][j] = found;
                        break;
                    }
                }
                if (found != -1) {
                    break;
                }
            }
        }
        return true;
    }
    
    // 选择大小最小的列（启发式）
    Node* colNode = root->right;
    for (Node* node = root->right; node != root; node = node->right) {
        if (node->size < colNode->size) {
            colNode = node;
        }
    }
    
    // 覆盖该列
    cover(colNode);
    
    // 遍历该列的所有行
    for (Node* rowNode = colNode->down; rowNode != colNode; rowNode = rowNode->down) {
        solution.push_back(rowNode->row);
        
        // 覆盖该行的所有其他列
        for (Node* node = rowNode->right; node != rowNode; node = node->right) {
            cover(node->column);
        }
        
        if (searchDLX(solution)) {
            return true;
        }
        
        // 回溯
        solution.pop_back();
        for (Node* node = rowNode->left; node != rowNode; node = node->left) {
            uncover(node->column);
        }
    }
    
    // 恢复该列
    uncover(colNode);
    
    return false;
}

bool Sudoku::solveDLX() {
    buildDLX();
    std::vector<int> solution;
    bool solved = searchDLX(solution);
    cleanupDLX();
    return solved;
}

void Sudoku::cleanupDLX() {
    for (auto& row : dlxRows) {
        for (Node* node : row) {
            delete node;
        }
    }
    for (Node* node : headerNodes) {
        delete node;
    }
    delete root;
}

bool Sudoku::generatePuzzle(int difficulty) {
    // 生成完整的终盘
    Sudoku temp;
    temp.solveBacktrack();
    board = temp.board;
    
    // 初始化位掩码
    initializeBitmasks();
    
    // 随机打乱单元格顺序
    std::vector<std::pair<int, int>> cells;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            cells.emplace_back(i, j);
        }
    }
    std::shuffle(cells.begin(), cells.end(), rng);
    
    // 根据难度确定要挖去的数字数量
    int toRemove = 0;
    switch (difficulty) {
        case EASY:
            toRemove = 40;
            break;
        case MEDIUM:
            toRemove = 50;
            break;
        case HARD:
            toRemove = 58;
            break;
        default:
            toRemove = 40;
    }
    
    int removed = 0;
    for (auto& cell : cells) {
        if (removed >= toRemove) break;
        
        int i = cell.first;
        int j = cell.second;
        int backup = board[i][j];
        
        // 挖去数字
        board[i][j] = EMPTY;
        int mask = 1 << (backup - 1);
        rows[i] &= ~mask;
        cols[j] &= ~mask;
        int boxIndex = (i / BOX_SIZE) * BOX_SIZE + (j / BOX_SIZE);
        boxes[boxIndex] &= ~mask;
        
        // 检查解是否唯一
        Sudoku check(*this);
        int solutions = check.countSolutions();
        if (solutions != 1) {
            // 解不唯一，恢复数字
            board[i][j] = backup;
            rows[i] |= mask;
            cols[j] |= mask;
            boxes[boxIndex] |= mask;
        } else {
            removed++;
        }
    }
    
    return removed >= toRemove;
}

int Sudoku::countSolutions() {
    auto emptyCells = getEmptyCells();
    if (emptyCells.empty()) return 1;
    
    int row = emptyCells[0].first;
    int col = emptyCells[0].second;
    int count = 0;
    
    for (int value = 1; value <= SIZE; ++value) {
        if (isValidMove(row, col, value)) {
            int mask = 1 << (value - 1);
            int boxIndex = (row / BOX_SIZE) * BOX_SIZE + (col / BOX_SIZE);
            
            // 放置数字
            board[row][col] = value;
            rows[row] |= mask;
            cols[col] |= mask;
            boxes[boxIndex] |= mask;
            
            count += countSolutions();
            if (count > 1) break; // 只需要知道是否超过1个解
            
            // 回溯
            board[row][col] = EMPTY;
            rows[row] &= ~mask;
            cols[col] &= ~mask;
            boxes[boxIndex] &= ~mask;
        }
    }
    
    return count;
}

std::string Sudoku::getBoardString() const {
    std::stringstream ss;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                ss << '.';
            } else {
                ss << board[i][j];
            }
        }
    }
    return ss.str();
}

void Sudoku::printBoard() const {
    const std::string horizontalLine = "\n+-------+-------+-------+\n";
    
    std::cout << horizontalLine;
    for (int i = 0; i < SIZE; ++i) {
        std::cout << "| ";
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                std::cout << ". ";
            } else {
                std::cout << board[i][j] << " ";
            }
            if ((j + 1) % BOX_SIZE == 0) {
                std::cout << "| ";
            }
        }
        if ((i + 1) % BOX_SIZE == 0) {
            std::cout << horizontalLine;
        } else {
            std::cout << '\n';
        }
    }
}

bool Sudoku::isValid() const {
    std::array<int, SIZE + 1> seen;
    
    // 检查每行
    for (int i = 0; i < SIZE; ++i) {
        seen.fill(0);
        for (int j = 0; j < SIZE; ++j) {
            int value = board[i][j];
            if (value != EMPTY && seen[value]++) {
                return false;
            }
        }
    }
    
    // 检查每列
    for (int j = 0; j < SIZE; ++j) {
        seen.fill(0);
        for (int i = 0; i < SIZE; ++i) {
            int value = board[i][j];
            if (value != EMPTY && seen[value]++) {
                return false;
            }
        }
    }
    
    // 检查每宫
    for (int box = 0; box < SIZE; ++box) {
        seen.fill(0);
        int startRow = (box / BOX_SIZE) * BOX_SIZE;
        int startCol = (box % BOX_SIZE) * BOX_SIZE;
        for (int i = 0; i < BOX_SIZE; ++i) {
            for (int j = 0; j < BOX_SIZE; ++j) {
                int value = board[startRow + i][startCol + j];
                if (value != EMPTY && seen[value]++) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

bool Sudoku::isSolved() const {
    if (!isValid()) return false;
    
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                return false;
            }
        }
    }
    
    return true;
}

void Sudoku::setCell(int row, int col, int value) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) return;
    
    int oldValue = board[row][col];
    if (oldValue == value) return;
    
    // 清除旧值的位掩码
    if (oldValue != EMPTY) {
        int mask = 1 << (oldValue - 1);
        rows[row] &= ~mask;
        cols[col] &= ~mask;
        int boxIndex = (row / BOX_SIZE) * BOX_SIZE + (col / BOX_SIZE);
        boxes[boxIndex] &= ~mask;
    }
    
    // 设置新值
    board[row][col] = value;
    if (value != EMPTY) {
        int mask = 1 << (value - 1);
        rows[row] |= mask;
        cols[col] |= mask;
        int boxIndex = (row / BOX_SIZE) * BOX_SIZE + (col / BOX_SIZE);
        boxes[boxIndex] |= mask;
    }
}

int Sudoku::getCell(int row, int col) const {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) return -1;
    return board[row][col];
}

std::vector<std::pair<int, int>> Sudoku::getEmptyCells() const {
    std::vector<std::pair<int, int>> emptyCells;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == EMPTY) {
                emptyCells.emplace_back(i, j);
            }
        }
    }
    return emptyCells;
}

std::pair<int, int> Sudoku::findNakedSingle() const {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != EMPTY) continue;
            
            int possible = 0;
            int value = 0;
            for (int k = 1; k <= SIZE; ++k) {
                int mask = 1 << (k - 1);
                int boxIndex = (i / BOX_SIZE) * BOX_SIZE + (j / BOX_SIZE);
                if (!(rows[i] & mask) && !(cols[j] & mask) && !(boxes[boxIndex] & mask)) {
                    possible++;
                    value = k;
                }
            }
            
            if (possible == 1) {
                return {i * SIZE + j, value};
            }
        }
    }
    return {-1, -1};
}

std::pair<int, int> Sudoku::findHiddenSingle() const {
    // 检查每行
    for (int i = 0; i < SIZE; ++i) {
        std::array<int, SIZE + 1> count;
        std::array<int, SIZE + 1> pos;
        count.fill(0);
        pos.fill(-1);
        
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] != EMPTY) continue;
            
            for (int k = 1; k <= SIZE; ++k) {
                int mask = 1 << (k - 1);
                int boxIndex = (i / BOX_SIZE) * BOX_SIZE + (j / BOX_SIZE);
                if (!(rows[i] & mask) && !(cols[j] & mask) && !(boxes[boxIndex] & mask)) {
                    count[k]++;
                    pos[k] = i * SIZE + j;
                }
            }
        }
        
        for (int k = 1; k <= SIZE; ++k) {
            if (count[k] == 1) {
                return {pos[k], k};
            }
        }
    }
    
    // 检查每列
    for (int j = 0; j < SIZE; ++j) {
        std::array<int, SIZE + 1> count;
        std::array<int, SIZE + 1> pos;
        count.fill(0);
        pos.fill(-1);
        
        for (int i = 0; i < SIZE; ++i) {
            if (board[i][j] != EMPTY) continue;
            
            for (int k = 1; k <= SIZE; ++k) {
                int mask = 1 << (k - 1);
                int boxIndex = (i / BOX_SIZE) * BOX_SIZE + (j / BOX_SIZE);
                if (!(rows[i] & mask) && !(cols[j] & mask) && !(boxes[boxIndex] & mask)) {
                    count[k]++;
                    pos[k] = i * SIZE + j;
                }
            }
        }
        
        for (int k = 1; k <= SIZE; ++k) {
            if (count[k] == 1) {
                return {pos[k], k};
            }
        }
    }
    
    // 检查每宫
    for (int box = 0; box < SIZE; ++box) {
        std::array<int, SIZE + 1> count;
        std::array<int, SIZE + 1> pos;
        count.fill(0);
        pos.fill(-1);
        
        int startRow = (box / BOX_SIZE) * BOX_SIZE;
        int startCol = (box % BOX_SIZE) * BOX_SIZE;
        for (int i = 0; i < BOX_SIZE; ++i) {
            for (int j = 0; j < BOX_SIZE; ++j) {
                int row = startRow + i;
                int col = startCol + j;
                if (board[row][col] != EMPTY) continue;
                
                for (int k = 1; k <= SIZE; ++k) {
                    int mask = 1 << (k - 1);
                    if (!(rows[row] & mask) && !(cols[col] & mask) && !(boxes[box] & mask)) {
                        count[k]++;
                        pos[k] = row * SIZE + col;
                    }
                }
            }
        }
        
        for (int k = 1; k <= SIZE; ++k) {
            if (count[k] == 1) {
                return {pos[k], k};
            }
        }
    }
    
    return {-1, -1};
}

std::pair<int, int> Sudoku::getHint() const {
    // 先找唯余法
    auto hint = findNakedSingle();
    if (hint.first != -1) {
        return hint;
    }
    
    // 再找摒除法
    hint = findHiddenSingle();
    if (hint.first != -1) {
        return hint;
    }
    
    // 没有基础提示
    return {-1, -1};
}
