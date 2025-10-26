#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QPushButton>
#include <QSpinBox>
#include <QLabel>
#include <QTextEdit>
#include <QTabWidget>
#include "grid.h"
#include "simulator.h"
#include "gridwidget.h"
#include "statisticswidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onStartStop();
    void onStep();
    void onReset();
    void onClear();
    void onGenerateInitial();
    void onLoadFromFile();
    void onSaveToFile();
    void onSpeedChanged(int value);
    void onTimerTick();
    void onToggleEdit();
    void updateUI();
    void showAnalysis();

private:
    // Модель
    Grid* grid;
    Simulator* simulator;

    // UI компоненты
    GridWidget* gridWidget;
    StatisticsWidget* statsWidget;
    QTabWidget* tabWidget;

    // Управление
    QPushButton* startStopButton;
    QPushButton* stepButton;
    QPushButton* resetButton;
    QPushButton* clearButton;
    QPushButton* generateButton;
    QPushButton* loadButton;
    QPushButton* saveButton;
    QPushButton* editButton;
    QPushButton* analysisButton;

    QSpinBox* speedSpinBox;
    QLabel* generationLabel;
    QLabel* cellsLabel;
    QLabel* statusLabel;
    QTextEdit* analysisText;

    // Таймер для автоматического выполнения
    QTimer* timer;
    bool isRunning;

    void setupUI();
    void createMenuBar();
    void createToolBar();
    void createCentralWidget();
    void updateStatistics();
};

#endif // MAINWINDOW_H
