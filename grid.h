#ifndef GRID_H
#define GRID_H

#include <vector>
#include <string>
#include <set>

struct CellPosition {
    int row;
    int col;

    bool operator<(const CellPosition& other) const {
        if (row != other.row) return row < other.row;
        return col < other.col;
    }

    bool operator==(const CellPosition& other) const {
        return row == other.row && col == other.col;
    }
};

class Grid {
public:
    Grid(int width = 50, int height = 50);

    // Основные операции
    void clear();
    void setCell(int row, int col, bool alive);
    bool getCell(int row, int col) const;
    void toggleCell(int row, int col);

    // Симуляция
    void nextGeneration();
    int countNeighbors(int row, int col) const;

    // Работа с файлами
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;

    // Генерация начальной конфигурации для варианта 18
    void generateInitialConfiguration();

    // Геттеры
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getAliveCells() const;
    int getGeneration() const { return generation; }

    // Анализ
    std::set<CellPosition> getAliveCellsSet() const;
    bool hasStablePattern() const;

private:
    int width;
    int height;
    int generation;
    std::vector<std::vector<bool>> cells;
    std::vector<std::vector<bool>> nextCells;

    // Для анализа стабильности
    std::vector<int> history;

    // Добавление паттернов
    void addGlider(int row, int col);
    void addBlinker(int row, int col);
    void addBlock(int row, int col);
    void addBeehive(int row, int col);
    void addToad(int row, int col);
    void addLWSS(int row, int col); // Lightweight spaceship
    void addPulsar(int row, int col);

    bool isValidPosition(int row, int col) const;
};

#endif // GRID_H
