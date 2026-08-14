#ifndef BLUEPRINTCANVAS_H
#define BLUEPRINTCANVAS_H

#include <QWidget>
#include <QList>
#include <QPoint>

class QPainter;
class QPaintEvent;
class QMouseEvent;

class BlueprintCanvas : public QWidget
{
public:
    explicit BlueprintCanvas(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void drawGrid(QPainter &painter);
    void drawAxes(QPainter &painter);
    void drawEngineeringMarks(QPainter &painter);
    void drawStrokes(QPainter &painter);

private:
    bool drawing = false;

    QList<QList<QPoint>> strokes;
};

#endif