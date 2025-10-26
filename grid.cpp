#include "grid.h"
#include <fstream>
#include <random>
#include <algorithm>

Grid::Grid(int width, int height)
    : width(width), height(height), generation(0) {
    cells.resize(height, std::vector<bool>(width, false));
    nextCells.resize(height, std::vector<bool>(width, false));
}

void Grid::clear() {
    for (auto& row : cells) {
        std::fill(row.begin(), row.end(), false);
    }
    generation = 0;
    history.clear();
}

void Grid::setCell(int row, int col, bool alive) {
    if (isValidPosition(row, col)) {
        cells[row][col] = alive;
    }
}

bool Grid::getCell(int row, int col) const {
    if (isValidPosition(row, col)) {
        return cells[row][col];
    }
    return false;
}

void Grid::toggleCell(int row, int col) {
    if (isValidPosition(row, col)) {
        cells[row][col] = !cells[row][col];
    }
}

int Grid::countNeighbors(int row, int col) const {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;

            int newRow = row + dr;
            int newCol = col + dc;

            if (isValidPosition(newRow, newCol) && cells[newRow][newCol]) {
                count++;
            }
        }
    }
    return count;
}

void Grid::nextGeneration() {
    // Применяем правила Conway's Game of Life
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            int neighbors = countNeighbors(row, col);
            bool isAlive = cells[row][col];

            if (isAlive) {
                // Клетка выживает с 2 или 3 соседями
                nextCells[row][col] = (neighbors == 2 || neighbors == 3);
            } else {
                // Клетка рождается с ровно 3 соседями
                nextCells[row][col] = (neighbors == 3);
            }
        }
    }

    // Обновляем текущее состояние
    cells = nextCells;
    generation++;

    // Сохраняем историю для анализа
    history.push_back(getAliveCells());
    if (history.size() > 100) {
        history.erase(history.begin());
    }
}

bool Grid::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    clear();

    int row = 0;
    std::string line;
    while (std::getline(file, line) && row < height) {
        for (int col = 0; col < std::min((int)line.length(), width); ++col) {
            if (line[col] == '1') {
                cells[row][col] = true;
            }
        }
        row++;
    }

    file.close();
    return true;
}

bool Grid::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            file << (cells[row][col] ? '1' : '0');
        }
        file << '\n';
    }

    file.close();
    return true;
}

int Grid::getAliveCells() const {
    int count = 0;
    for (const auto& row : cells) {
        for (bool cell : row) {
            if (cell) count++;
        }
    }
    return count;
}

std::set<CellPosition> Grid::getAliveCellsSet() const {
    std::set<CellPosition> aliveCells;
    for (int row = 0; row < height; ++row) {
        for (int col = 0; col < width; ++col) {
            if (cells[row][col]) {
                aliveCells.insert({row, col});
            }
        }
    }
    return aliveCells;
}

bool Grid::hasStablePattern() const {
    if (history.size() < 10) return false;

    // Проверяем на стабильность (одинаковое количество клеток)
    int lastCount = history.back();
    bool stable = true;
    for (int i = history.size() - 10; i < history.size(); ++i) {
        if (history[i] != lastCount) {
            stable = false;
            break;
        }
    }

    return stable;
}

bool Grid::isValidPosition(int row, int col) const {
    return row >= 0 && row < height && col >= 0 && col < width;
}

// Паттерны

void Grid::addGlider(int row, int col) {
    // Глайдер - движущаяся конфигурация
    //  *
    //   *
    // ***
    setCell(row, col + 1, true);
    setCell(row + 1, col + 2, true);
    setCell(row + 2, col, true);
    setCell(row + 2, col + 1, true);
    setCell(row + 2, col + 2, true);
}

void Grid::addBlinker(int row, int col) {
    // Мигалка - период 2
    // ***
    setCell(row, col, true);
    setCell(row, col + 1, true);
    setCell(row, col + 2, true);
}

void Grid::addBlock(int row, int col) {
    // Блок - стабильная конфигурация
    // **
    // **
    setCell(row, col, true);
    setCell(row, col + 1, true);
    setCell(row + 1, col, true);
    setCell(row + 1, col + 1, true);
}

void Grid::addBeehive(int row, int col) {
    // Улей - стабильная конфигурация
    //  **
    // *  *
    //  **
    setCell(row, col + 1, true);
    setCell(row, col + 2, true);
    setCell(row + 1, col, true);
    setCell(row + 1, col + 3, true);
    setCell(row + 2, col + 1, true);
    setCell(row + 2, col + 2, true);
}

void Grid::addToad(int row, int col) {
    // Жаба - период 2
    //  ***
    // ***
    setCell(row, col + 1, true);
    setCell(row, col + 2, true);
    setCell(row, col + 3, true);
    setCell(row + 1, col, true);
    setCell(row + 1, col + 1, true);
    setCell(row + 1, col + 2, true);
}

void Grid::addLWSS(int row, int col) {
    // Легкий космический корабль - движущийся
    //  *  *
    //     *
    // *   *
    //  ****
    setCell(row, col + 1, true);
    setCell(row, col + 4, true);
    setCell(row + 1, col, true);
    setCell(row + 2, col, true);
    setCell(row + 2, col + 4, true);
    setCell(row + 3, col, true);
    setCell(row + 3, col + 1, true);
    setCell(row + 3, col + 2, true);
    setCell(row + 3, col + 3, true);
}

void Grid::addPulsar(int row, int col) {
    // Пульсар - период 3, большая конфигурация
    int pattern[13][13] = {
        {0,0,1,1,1,0,0,0,1,1,1,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,0,0,1,0,1,0,0,0,0,1},
        {1,0,0,0,0,1,0,1,0,0,0,0,1},
        {1,0,0,0,0,1,0,1,0,0,0,0,1},
        {0,0,1,1,1,0,0,0,1,1,1,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,1,1,1,0,0,0,1,1,1,0,0},
        {1,0,0,0,0,1,0,1,0,0,0,0,1},
        {1,0,0,0,0,1,0,1,0,0,0,0,1},
        {1,0,0,0,0,1,0,1,0,0,0,0,1},
        {0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,1,1,1,0,0,0,1,1,1,0,0}
    };

    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 13; ++j) {
            if (pattern[i][j]) {
                setCell(row + i, col + j, true);
            }
        }
    }
}

void Grid::generateInitialConfiguration() {
    clear();

    // Вариант 18: 19 групп, 200 клеток, 5 движущихся конфигураций

    std::random_device rd;
    std::mt19937 gen(rd());

    int cellsPlaced = 0;
    int groupsPlaced = 0;
    int movingPatterns = 0;

    // Размещаем 5 движущихся конфигураций
    // Глайдеры (5 клеток каждый)
    addGlider(5, 5);
    cellsPlaced += 5;
    groupsPlaced++;
    movingPatterns++;

    addGlider(5, 25);
    cellsPlaced += 5;
    groupsPlaced++;
    movingPatterns++;

    addGlider(25, 5);
    cellsPlaced += 5;
    groupsPlaced++;
    movingPatterns++;

    // LWSS (9 клеток)
    addLWSS(10, 35);
    cellsPlaced += 9;
    groupsPlaced++;
    movingPatterns++;

    // Еще один глайдер
    addGlider(35, 35);
    cellsPlaced += 5;
    groupsPlaced++;
    movingPatterns++;

    // Периодические паттерны (3 штуки)
    addBlinker(8, 15);
    cellsPlaced += 3;
    groupsPlaced++;

    addToad(15, 20);
    cellsPlaced += 6;
    groupsPlaced++;

    addBlinker(30, 15);
    cellsPlaced += 3;
    groupsPlaced++;

    // Стабильные паттерны (4 штуки)
    addBlock(12, 8);
    cellsPlaced += 4;
    groupsPlaced++;

    addBeehive(20, 10);
    cellsPlaced += 6;
    groupsPlaced++;

    addBlock(28, 8);
    cellsPlaced += 4;
    groupsPlaced++;

    addBeehive(35, 10);
    cellsPlaced += 6;
    groupsPlaced++;

    // Пульсар (большой периодический паттерн)
    addPulsar(3, 30);
    cellsPlaced += 48;
    groupsPlaced++;

    // Остальные 7 групп - случайные небольшие конфигурации
    std::uniform_int_distribution<> distRow(5, height - 10);
    std::uniform_int_distribution<> distCol(5, width - 10);
    std::uniform_int_distribution<> patternType(0, 3);

    while (groupsPlaced < 19 && cellsPlaced < 200) {
        int r = distRow(gen);
        int c = distCol(gen);

        // Проверяем, что место свободно (нет клеток в радиусе 5)
        bool canPlace = true;
        for (int dr = -5; dr <= 5 && canPlace; ++dr) {
            for (int dc = -5; dc <= 5 && canPlace; ++dc) {
                if (isValidPosition(r + dr, c + dc) && cells[r + dr][c + dc]) {
                    canPlace = false;
                }
            }
        }

        if (!canPlace) continue;

        int type = patternType(gen);
        int cellsBefore = getAliveCells();

        switch (type) {
        case 0:
            if (cellsPlaced + 3 <= 200) {
                addBlinker(r, c);
            }
            break;
        case 1:
            if (cellsPlaced + 4 <= 200) {
                addBlock(r, c);
            }
            break;
        case 2:
            if (cellsPlaced + 6 <= 200) {
                addBeehive(r, c);
            }
            break;
        case 3:
            if (cellsPlaced + 6 <= 200) {
                addToad(r, c);
            }
            break;
        }

        int cellsAdded = getAliveCells() - cellsBefore;
        if (cellsAdded > 0) {
            cellsPlaced += cellsAdded;
            groupsPlaced++;
        }
    }
}
