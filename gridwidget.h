#ifndef GRIDWIDGET_H
#define GRIDWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include "grid.h"

class GridWidget : public QWidget {
    Q_OBJECT

public:
    explicit GridWidget(QWidget* parent = nullptr);

    void setGrid(Grid* grid);
    void setEditMode(bool enabled);

    QSize sizeHint() const override;

signals:
    void cellClicked(int row, int col);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    Grid* grid;
    bool editMode;
    int cellSize;
    int offsetX;
    int offsetY;

    void drawGrid(QPainter& painter);
    void drawCells(QPainter& painter);
    void getCellAtPosition(int x, int y, int& row, int& col);
};

#endif // GRIDWIDGET_H
