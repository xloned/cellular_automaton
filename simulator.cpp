#include "simulator.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

Simulator::Simulator(Grid* grid)
    : grid(grid), previousAliveCells(0) {
    reset();
}

void Simulator::step() {
    previousAliveCells = grid->getAliveCells();
    grid->nextGeneration();
    updateStatistics();
}

void Simulator::reset() {
    statistics.clear();
    previousAliveCells = grid->getAliveCells();
    updateStatistics();
}

void Simulator::run(int generations) {
    for (int i = 0; i < generations; ++i) {
        step();
    }
}

void Simulator::updateStatistics() {
    int currentAlive = grid->getAliveCells();
    int born = 0;
    int died = 0;

    if (currentAlive > previousAliveCells) {
        born = currentAlive - previousAliveCells;
    } else {
        died = previousAliveCells - currentAlive;
    }

    GenerationStats stats;
    stats.generation = grid->getGeneration();
    stats.aliveCells = currentAlive;
    stats.bornCells = born;
    stats.diedCells = died;

    statistics.push_back(stats);
}

std::string Simulator::getAnalysisReport() const {
    std::ostringstream report;

    report << "=== Анализ симуляции ===\n\n";
    report << "Текущее поколение: " << grid->getGeneration() << "\n";
    report << "Живых клеток: " << grid->getAliveCells() << "\n\n";

    if (statistics.size() > 1) {
        // Максимум и минимум
        int maxCells = 0;
        int minCells = statistics[0].aliveCells;
        int maxGen = 0;
        int minGen = 0;

        for (size_t i = 0; i < statistics.size(); ++i) {
            if (statistics[i].aliveCells > maxCells) {
                maxCells = statistics[i].aliveCells;
                maxGen = statistics[i].generation;
            }
            if (statistics[i].aliveCells < minCells) {
                minCells = statistics[i].aliveCells;
                minGen = statistics[i].generation;
            }
        }

        report << "Максимум клеток: " << maxCells
               << " (поколение " << maxGen << ")\n";
        report << "Минимум клеток: " << minCells
               << " (поколение " << minGen << ")\n\n";

        // Средние значения
        double avgAlive = 0;
        double avgBorn = 0;
        double avgDied = 0;

        for (const auto& stat : statistics) {
            avgAlive += stat.aliveCells;
            avgBorn += stat.bornCells;
            avgDied += stat.diedCells;
        }

        avgAlive /= statistics.size();
        avgBorn /= statistics.size();
        avgDied /= statistics.size();

        report << std::fixed << std::setprecision(2);
        report << "Среднее количество живых клеток: " << avgAlive << "\n";
        report << "Среднее количество рождений за поколение: " << avgBorn << "\n";
        report << "Среднее количество смертей за поколение: " << avgDied << "\n\n";

        // Проверка на стабильность
        if (grid->hasStablePattern()) {
            report << "Статус: СТАБИЛЬНАЯ КОНФИГУРАЦИЯ\n";
        } else if (statistics.size() > 10) {
            // Проверка на периодичность
            bool isPeriodic = false;
            int period = 0;

            for (int p = 2; p <= 10 && !isPeriodic; ++p) {
                if (statistics.size() >= 3 * p) {
                    bool matches = true;
                    for (int i = 0; i < p && matches; ++i) {
                        int idx1 = statistics.size() - 1 - i;
                        int idx2 = statistics.size() - 1 - i - p;
                        if (statistics[idx1].aliveCells != statistics[idx2].aliveCells) {
                            matches = false;
                        }
                    }
                    if (matches) {
                        isPeriodic = true;
                        period = p;
                    }
                }
            }

            if (isPeriodic) {
                report << "Статус: ПЕРИОДИЧЕСКАЯ КОНФИГУРАЦИЯ (период "
                       << period << ")\n";
            } else {
                report << "Статус: ДИНАМИЧЕСКАЯ КОНФИГУРАЦИЯ\n";
            }
        }
    }

    return report.str();
}
