#ifndef STATISTICSWIDGET_H
#define STATISTICSWIDGET_H

#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QtCharts/QValueAxis>
#include "simulator.h"

class StatisticsWidget : public QWidget {
    Q_OBJECT

public:
    explicit StatisticsWidget(QWidget* parent = nullptr);

    void updateStatistics(const Simulator* simulator);
    void clear();

private:
    QChartView* chartView;
    QChart* chart;
    QLineSeries* aliveSeries;
    QLineSeries* bornSeries;
    QLineSeries* diedSeries;
    QValueAxis* axisX;
    QValueAxis* axisY;

    void setupChart();
};

#endif // STATISTICSWIDGET_H
