#include "statisticswidget.h"
#include <QVBoxLayout>

StatisticsWidget::StatisticsWidget(QWidget* parent)
    : QWidget(parent) {
    setupChart();

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(chartView);
    layout->setContentsMargins(0, 0, 0, 0);
}

void StatisticsWidget::setupChart() {
    // Создаем серии данных
    aliveSeries = new QLineSeries();
    aliveSeries->setName("Живые клетки");
    aliveSeries->setColor(QColor(0, 255, 100));

    bornSeries = new QLineSeries();
    bornSeries->setName("Рождено");
    bornSeries->setColor(QColor(100, 200, 255));

    diedSeries = new QLineSeries();
    diedSeries->setName("Умерло");
    diedSeries->setColor(QColor(255, 100, 100));

    // Создаем график
    chart = new QChart();
    chart->addSeries(aliveSeries);
    chart->addSeries(bornSeries);
    chart->addSeries(diedSeries);
    chart->setTitle("Статистика клеточного автомата");
    chart->setAnimationOptions(QChart::NoAnimation);
    chart->setTheme(QChart::ChartThemeDark);

    // Оси
    axisX = new QValueAxis();
    axisX->setTitleText("Поколение");
    axisX->setLabelFormat("%d");
    axisX->setTickCount(10);

    axisY = new QValueAxis();
    axisY->setTitleText("Количество клеток");
    axisY->setLabelFormat("%d");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);

    aliveSeries->attachAxis(axisX);
    aliveSeries->attachAxis(axisY);
    bornSeries->attachAxis(axisX);
    bornSeries->attachAxis(axisY);
    diedSeries->attachAxis(axisX);
    diedSeries->attachAxis(axisY);

    // Отображение
    chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
}

void StatisticsWidget::updateStatistics(const Simulator* simulator) {
    const auto& stats = simulator->getStatistics();

    if (stats.empty()) return;

    // Очищаем старые данные
    aliveSeries->clear();
    bornSeries->clear();
    diedSeries->clear();

    // Добавляем новые точки
    int maxAlive = 0;
    int maxGen = 0;

    for (const auto& stat : stats) {
        aliveSeries->append(stat.generation, stat.aliveCells);
        bornSeries->append(stat.generation, stat.bornCells);
        diedSeries->append(stat.generation, stat.diedCells);

        if (stat.aliveCells > maxAlive) {
            maxAlive = stat.aliveCells;
        }
        if (stat.generation > maxGen) {
            maxGen = stat.generation;
        }
    }

    // Обновляем диапазоны осей
    axisX->setRange(0, maxGen + 1);
    axisY->setRange(0, maxAlive * 1.1 + 10);
}

void StatisticsWidget::clear() {
    aliveSeries->clear();
    bornSeries->clear();
    diedSeries->clear();
    axisX->setRange(0, 10);
    axisY->setRange(0, 100);
}
