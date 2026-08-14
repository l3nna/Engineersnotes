#include "BlueprintCanvas.h"

#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>

BlueprintCanvas::BlueprintCanvas(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(600, 400);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setCursor(Qt::CrossCursor);
}

void BlueprintCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), QColor("#071A2B"));

    drawGrid(painter);
    drawAxes(painter);
    drawEngineeringMarks(painter);
    drawStrokes(painter);
}

void BlueprintCanvas::drawGrid(QPainter &painter)
{
    const int smallGrid = 20;
    const int largeGrid = 100;

    painter.setPen(QPen(QColor("#103247"), 1));

    for (int x = 0; x <= width(); x += smallGrid)
        painter.drawLine(x, 0, x, height());

    for (int y = 0; y <= height(); y += smallGrid)
        painter.drawLine(0, y, width(), y);

    painter.setPen(QPen(QColor("#1A4357"), 1));

    for (int x = 0; x <= width(); x += largeGrid)
        painter.drawLine(x, 0, x, height());

    for (int y = 0; y <= height(); y += largeGrid)
        painter.drawLine(0, y, width(), y);
}

void BlueprintCanvas::drawAxes(QPainter &painter)
{
    const int originX = 100;
    const int originY = 100;

    painter.setPen(QPen(QColor("#3A7895"), 1));

    painter.drawLine(originX, originY, width(), originY);
    painter.drawLine(originX, originY, originX, height());

    painter.setBrush(QColor("#54C7F5"));

    painter.drawEllipse(
        originX - 3,
        originY - 3,
        6,
        6
    );

    painter.setPen(QColor("#5595B1"));

    painter.drawText(width() - 25, originY - 8, "X");
    painter.drawText(originX + 8, 20, "Y");
    painter.drawText(originX + 8, originY + 18, "0");
}

void BlueprintCanvas::drawEngineeringMarks(QPainter &painter)
{
    painter.setPen(QPen(QColor("#24546B"), 1));

    painter.drawLine(30, 30, 80, 30);
    painter.drawLine(30, 30, 30, 80);

    painter.drawText(38, 48, "REF");

    int x = width() - 130;
    int y = height() - 35;

    painter.drawLine(x, y, x + 80, y);
    painter.drawLine(x, y - 5, x, y + 5);
    painter.drawLine(x + 80, y - 5, x + 80, y + 5);

    painter.drawText(x + 20, y - 10, "10 mm");
}

void BlueprintCanvas::drawStrokes(QPainter &painter)
{
    QPen pen(QColor("#7FDBFF"), 3);

    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);

    painter.setPen(pen);

    for (const QList<QPoint> &stroke : strokes)
    {
        if (stroke.size() < 2)
            continue;

        for (int i = 1; i < stroke.size(); ++i)
        {
            painter.drawLine(
                stroke[i - 1],
                stroke[i]
            );
        }
    }
}

void BlueprintCanvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        drawing = true;

        QList<QPoint> stroke;

        stroke.append(event->position().toPoint());

        strokes.append(stroke);

        update();
    }

    QWidget::mousePressEvent(event);
}

void BlueprintCanvas::mouseMoveEvent(QMouseEvent *event)
{
    if (drawing && !strokes.isEmpty())
    {
        strokes.last().append(
            event->position().toPoint()
        );

        update();
    }

    QWidget::mouseMoveEvent(event);
}

void BlueprintCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        drawing = false;
    }

    QWidget::mouseReleaseEvent(event);
}