#ifndef BLUEPRINTCANVAS_H
#define BLUEPRINTCANVAS_H

#include <QWidget>
#include <QList>
#include <QPoint>
#include <QLine>
#include <QJsonObject>

class QPainter;
class QPaintEvent;
class QMouseEvent;

class BlueprintCanvas : public QWidget
{
public:

    enum class Tool
    {
        Select,
        Draw,
        Line
    };

    explicit BlueprintCanvas(QWidget *parent = nullptr);

    void setTool(Tool tool);

    Tool currentTool() const;

    // Project functions
    void clearCanvas();

    bool saveToJson(QJsonObject &json) const;
    bool loadFromJson(const QJsonObject &json);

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
    void drawLines(QPainter &painter);

private:

    Tool activeTool = Tool::Select;

    bool drawing = false;

    QPoint lastPoint;

    QPoint lineStart;
    QPoint lineEnd;

    QList<QList<QPoint>> strokes;

    QList<QLine> lines;
};

#endif