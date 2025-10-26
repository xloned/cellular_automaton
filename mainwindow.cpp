#include "mainwindow.h"
#include <QMenuBar>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QSplitter>
#include <QGroupBox>
#include <QStatusBar>
#include <QStandardPaths>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), isRunning(false) {

    // Создаем модель
    grid = new Grid(50, 50);
    simulator = new Simulator(grid);

    // Таймер
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::onTimerTick);

    setupUI();
    updateUI();

    setWindowTitle("Клеточный автомат - Вариант 18");
    resize(1400, 900);
}

MainWindow::~MainWindow() {
    delete simulator;
    delete grid;
}

void MainWindow::setupUI() {
    createMenuBar();
    createToolBar();
    createCentralWidget();
    statusBar()->showMessage("Готов");
}

void MainWindow::createMenuBar() {
    QMenu* fileMenu = menuBar()->addMenu("&Файл");

    QAction* loadAction = fileMenu->addAction("&Загрузить");
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadFromFile);

    QAction* saveAction = fileMenu->addAction("&Сохранить");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveToFile);

    fileMenu->addSeparator();

    QAction* exitAction = fileMenu->addAction("&Выход");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    QMenu* simMenu = menuBar()->addMenu("&Симуляция");

    QAction* startAction = simMenu->addAction("&Старт/Стоп");
    startAction->setShortcut(Qt::Key_Space);
    connect(startAction, &QAction::triggered, this, &MainWindow::onStartStop);

    QAction* stepAction = simMenu->addAction("&Шаг");
    stepAction->setShortcut(Qt::Key_Right);
    connect(stepAction, &QAction::triggered, this, &MainWindow::onStep);

    QAction* resetAction = simMenu->addAction("&Сброс");
    resetAction->setShortcut(Qt::Key_R);
    connect(resetAction, &QAction::triggered, this, &MainWindow::onReset);

    simMenu->addSeparator();

    QAction* generateAction = simMenu->addAction("&Генерировать начальную конфигурацию");
    connect(generateAction, &QAction::triggered, this, &MainWindow::onGenerateInitial);

    QMenu* helpMenu = menuBar()->addMenu("&Помощь");

    QAction* aboutAction = helpMenu->addAction("&О программе");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "О программе",
                           "Клеточный автомат (Игра \"Жизнь\")\n\n"
                           "Вариант 18\n"
                           "19 групп клеток\n"
                           "5 движущихся конфигураций\n\n"
                           "Управление:\n"
                           "Пробел - Старт/Стоп\n"
                           "→ - Шаг\n"
                           "R - Сброс\n"
                           "Колесико мыши - Зум");
    });
}

void MainWindow::createToolBar() {
    QToolBar* toolbar = addToolBar("Управление");
    toolbar->setMovable(false);

    startStopButton = new QPushButton("▶ Старт");
    startStopButton->setMinimumWidth(100);
    connect(startStopButton, &QPushButton::clicked, this, &MainWindow::onStartStop);
    toolbar->addWidget(startStopButton);

    stepButton = new QPushButton("→ Шаг");
    connect(stepButton, &QPushButton::clicked, this, &MainWindow::onStep);
    toolbar->addWidget(stepButton);

    resetButton = new QPushButton("⟲ Сброс");
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::onReset);
    toolbar->addWidget(resetButton);

    toolbar->addSeparator();

    clearButton = new QPushButton("✖ Очистить");
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClear);
    toolbar->addWidget(clearButton);

    generateButton = new QPushButton("⚡ Генерировать");
    connect(generateButton, &QPushButton::clicked, this, &MainWindow::onGenerateInitial);
    toolbar->addWidget(generateButton);

    toolbar->addSeparator();

    editButton = new QPushButton("✏ Режим редактирования");
    editButton->setCheckable(true);
    connect(editButton, &QPushButton::toggled, this, &MainWindow::onToggleEdit);
    toolbar->addWidget(editButton);

    toolbar->addSeparator();

    toolbar->addWidget(new QLabel(" Скорость: "));
    speedSpinBox = new QSpinBox();
    speedSpinBox->setRange(1, 100);
    speedSpinBox->setValue(10);
    speedSpinBox->setSuffix(" пок/сек");
    connect(speedSpinBox, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MainWindow::onSpeedChanged);
    toolbar->addWidget(speedSpinBox);

    toolbar->addSeparator();

    loadButton = new QPushButton("📁 Загрузить");
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onLoadFromFile);
    toolbar->addWidget(loadButton);

    saveButton = new QPushButton("💾 Сохранить");
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::onSaveToFile);
    toolbar->addWidget(saveButton);
}

void MainWindow::createCentralWidget() {
    QWidget* central = new QWidget();
    setCentralWidget(central);

    QHBoxLayout* mainLayout = new QHBoxLayout(central);

    // Левая панель - визуализация
    QVBoxLayout* leftLayout = new QVBoxLayout();

    gridWidget = new GridWidget();
    gridWidget->setGrid(grid);
    leftLayout->addWidget(gridWidget);

    // Информация
    QHBoxLayout* infoLayout = new QHBoxLayout();

    generationLabel = new QLabel("Поколение: 0");
    generationLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    infoLayout->addWidget(generationLabel);

    cellsLabel = new QLabel("Клеток: 0");
    cellsLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    infoLayout->addWidget(cellsLabel);

    infoLayout->addStretch();

    leftLayout->addLayout(infoLayout);

    mainLayout->addLayout(leftLayout, 2);

    // Правая панель - вкладки
    tabWidget = new QTabWidget();

    // Вкладка статистики
    statsWidget = new StatisticsWidget();
    tabWidget->addTab(statsWidget, "Графики");

    // Вкладка анализа
    QWidget* analysisTab = new QWidget();
    QVBoxLayout* analysisLayout = new QVBoxLayout(analysisTab);

    analysisButton = new QPushButton("Обновить анализ");
    connect(analysisButton, &QPushButton::clicked, this, &MainWindow::showAnalysis);
    analysisLayout->addWidget(analysisButton);

    analysisText = new QTextEdit();
    analysisText->setReadOnly(true);
    analysisText->setStyleSheet("font-family: 'Courier New'; font-size: 12px;");
    analysisLayout->addWidget(analysisText);

    tabWidget->addTab(analysisTab, "Анализ");

    mainLayout->addWidget(tabWidget, 1);
}

void MainWindow::onStartStop() {
    isRunning = !isRunning;

    if (isRunning) {
        startStopButton->setText("⏸ Стоп");
        stepButton->setEnabled(false);
        editButton->setEnabled(false);
        timer->start(1000 / speedSpinBox->value());
        statusBar()->showMessage("Симуляция запущена");
    } else {
        startStopButton->setText("▶ Старт");
        stepButton->setEnabled(true);
        editButton->setEnabled(true);
        timer->stop();
        statusBar()->showMessage("Симуляция остановлена");
    }
}

void MainWindow::onStep() {
    simulator->step();
    updateUI();
    statusBar()->showMessage(QString("Поколение %1").arg(grid->getGeneration()));
}

void MainWindow::onReset() {
    if (isRunning) {
        onStartStop();
    }

    // Сохраняем начальную конфигурацию
    QString tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/initial_config.txt";
    grid->saveToFile(tempPath.toStdString());
    grid->loadFromFile(tempPath.toStdString());

    simulator->reset();
    updateUI();
    statusBar()->showMessage("Сброс к начальной конфигурации");
}

void MainWindow::onClear() {
    if (isRunning) {
        onStartStop();
    }

    grid->clear();
    simulator->reset();
    updateUI();
    statusBar()->showMessage("Поле очищено");
}

void MainWindow::onGenerateInitial() {
    if (isRunning) {
        onStartStop();
    }

    grid->generateInitialConfiguration();
    simulator->reset();
    updateUI();

    QMessageBox::information(this, "Конфигурация создана",
                             QString("Создана начальная конфигурация:\n\n"
                                     "Всего клеток: %1\n"
                                     "Групп: 19\n"
                                     "Движущихся конфигураций: 5\n"
                                     "Периодических: 3\n"
                                     "Стабильных: 4\n"
                                     "Других: 7")
                                 .arg(grid->getAliveCells()));

    statusBar()->showMessage("Начальная конфигурация создана");
}

void MainWindow::onLoadFromFile() {
    if (isRunning) {
        onStartStop();
    }

    QString filename = QFileDialog::getOpenFileName(this,
                                                    "Загрузить конфигурацию", "", "Text Files (*.txt);;All Files (*)");

    if (!filename.isEmpty()) {
        if (grid->loadFromFile(filename.toStdString())) {
            simulator->reset();
            updateUI();
            statusBar()->showMessage("Конфигурация загружена из " + filename);
        } else {
            QMessageBox::warning(this, "Ошибка",
                                 "Не удалось загрузить файл!");
        }
    }
}

void MainWindow::onSaveToFile() {
    QString filename = QFileDialog::getSaveFileName(this,
                                                    "Сохранить конфигурацию", "", "Text Files (*.txt);;All Files (*)");

    if (!filename.isEmpty()) {
        if (grid->saveToFile(filename.toStdString())) {
            statusBar()->showMessage("Конфигурация сохранена в " + filename);
        } else {
            QMessageBox::warning(this, "Ошибка",
                                 "Не удалось сохранить файл!");
        }
    }
}

void MainWindow::onSpeedChanged(int value) {
    if (isRunning) {
        timer->setInterval(1000 / value);
    }
}

void MainWindow::onTimerTick() {
    simulator->step();
    updateUI();
}

void MainWindow::onToggleEdit() {
    gridWidget->setEditMode(editButton->isChecked());
    statusBar()->showMessage(editButton->isChecked() ?
                                 "Режим редактирования включен" : "Режим редактирования выключен");
}

void MainWindow::updateUI() {
    generationLabel->setText(QString("Поколение: %1").arg(grid->getGeneration()));
    cellsLabel->setText(QString("Клеток: %1").arg(grid->getAliveCells()));

    gridWidget->update();
    updateStatistics();
}

void MainWindow::updateStatistics() {
    statsWidget->updateStatistics(simulator);
}

void MainWindow::showAnalysis() {
    QString analysis = QString::fromStdString(simulator->getAnalysisReport());
    analysisText->setText(analysis);
    statusBar()->showMessage("Анализ обновлен");
}
