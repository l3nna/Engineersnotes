#include "BlueprintCanvas.h"

#include <QPainter>
#include <QPaintEvent>

BlueprintCanvas::BlueprintCanvas(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(600, 400);
}

void BlueprintCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.fillRect(rect(), QColor("#071A2B"));

    painter.setPen(QColor("#12384D"));

    const int gridSize = 40;

    for (int x = 0; x < width(); x += gridSize)
    {
        painter.drawLine(x, 0, x, height());
    }

    for (int y = 0; y < height(); y += gridSize)
    {
        painter.drawLine(0, y, width(), y);
    }
}