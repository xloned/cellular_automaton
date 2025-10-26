#include "gridwidget.h"
#include <QWheelEvent>
#include <algorithm>

GridWidget::GridWidget(QWidget* parent)
    : QWidget(parent), grid(nullptr), editMode(false),
    cellSize(12), offsetX(0), offsetY(0) {
    setMouseTracking(true);
    setMinimumSize(600, 600);
}

void GridWidget::setGrid(Grid* grid) {
    this->grid = grid;
    update();
}

void GridWidget::setEditMode(bool enabled) {
    editMode = enabled;
    setCursor(enabled ? Qt::CrossCursor : Qt::ArrowCursor);
}

QSize GridWidget::sizeHint() const {
    return QSize(800, 800);
}

void GridWidget::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    // Фон
    painter.fillRect(rect(), Qt::black);

    if (grid) {
        drawGrid(painter);
        drawCells(painter);
    }
}

void GridWidget::drawGrid(QPainter& painter) {
    painter.setPen(QColor(40, 40, 40));

    int gridWidth = grid->getWidth();
    int gridHeight = grid->getHeight();

    // Вертикальные линии
    for (int col = 0; col <= gridWidth; ++col) {
        int x = offsetX + col * cellSize;
        if (x >= 0 && x < width()) {
            painter.drawLine(x, 0, x, height());
        }
    }

    // Горизонтальные линии
    for (int row = 0; row <= gridHeight; ++row) {
        int y = offsetY + row * cellSize;
        if (y >= 0 && y < height()) {
            painter.drawLine(0, y, width(), y);
        }
    }
}

void GridWidget::drawCells(QPainter& painter) {
    int gridWidth = grid->getWidth();
    int gridHeight = grid->getHeight();

    // Рисуем только видимые клетки
    int startRow = std::max(0, -offsetY / cellSize - 1);
    int endRow = std::min(gridHeight, (-offsetY + height()) / cellSize + 1);
    int startCol = std::max(0, -offsetX / cellSize - 1);
    int endCol = std::min(gridWidth, (-offsetX + width()) / cellSize + 1);

    for (int row = startRow; row < endRow; ++row) {
        for (int col = startCol; col < endCol; ++col) {
            if (grid->getCell(row, col)) {
                int x = offsetX + col * cellSize + 1;
                int y = offsetY + row * cellSize + 1;

                // Цвет клетки - зеленый с градиентом
                QColor cellColor(0, 255, 100);
                painter.fillRect(x, y, cellSize - 1, cellSize - 1, cellColor);
            }
        }
    }
}

void GridWidget::getCellAtPosition(int x, int y, int& row, int& col) {
    col = (x - offsetX) / cellSize;
    row = (y - offsetY) / cellSize;
}

void GridWidget::mousePressEvent(QMouseEvent* event) {
    if (!grid || !editMode) return;

    int row, col;
    getCellAtPosition(event->pos().x(), event->pos().y(), row, col);

    if (row >= 0 && row < grid->getHeight() &&
        col >= 0 && col < grid->getWidth()) {
        grid->toggleCell(row, col);
        emit cellClicked(row, col);
        update();
    }
}

void GridWidget::mouseMoveEvent(QMouseEvent* event) {
    if (!grid || !editMode) return;

    if (event->buttons() & Qt::LeftButton) {
        int row, col;
        getCellAtPosition(event->pos().x(), event->pos().y(), row, col);

        if (row >= 0 && row < grid->getHeight() &&
            col >= 0 && col < grid->getWidth()) {
            grid->setCell(row, col, true);
            update();
        }
    }
}

void GridWidget::wheelEvent(QWheelEvent* event) {
    // Зум колесиком мыши
    int delta = event->angleDelta().y();
    if (delta > 0 && cellSize < 50) {
        cellSize += 2;
    } else if (delta < 0 && cellSize > 4) {
        cellSize -= 2;
    }
    update();
    event->accept();
}
