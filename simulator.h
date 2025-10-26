#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "grid.h"
#include <vector>
#include <string>

struct GenerationStats {
    int generation;
    int aliveCells;
    int bornCells;
    int diedCells;
};

class Simulator {
public:
    Simulator(Grid* grid);

    void step();
    void reset();
    void run(int generations);

    const std::vector<GenerationStats>& getStatistics() const { return statistics; }

    std::string getAnalysisReport() const;

private:
    Grid* grid;
    std::vector<GenerationStats> statistics;

    void updateStatistics();
    int previousAliveCells;
};

#endif // SIMULATOR_H
