#include "BlueprintCanvas.h"

#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>

#include <QJsonArray>
#include <QJsonObject>

// ============================================================
// Constructor
// ============================================================

BlueprintCanvas::BlueprintCanvas(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(600, 400);

    setMouseTracking(true);

    setFocusPolicy(Qt::StrongFocus);

    setCursor(Qt::CrossCursor);
}

// ============================================================
// Tool System
// ============================================================

void BlueprintCanvas::setTool(Tool tool)
{
    activeTool = tool;

    drawing = false;

    update();
}

BlueprintCanvas::Tool BlueprintCanvas::currentTool() const
{
    return activeTool;
}

// ============================================================
// Clear Canvas
// ============================================================

void BlueprintCanvas::clearCanvas()
{
    strokes.clear();
    lines.clear();

    drawing = false;

    update();
}

// ============================================================
// SAVE TO JSON
// ============================================================

bool BlueprintCanvas::saveToJson(QJsonObject &json) const
{
    // --------------------------------------------------------
    // Freehand strokes
    // --------------------------------------------------------

    QJsonArray strokesArray;

    for (const QList<QPoint> &stroke : strokes)
    {
        QJsonArray pointsArray;

        for (const QPoint &point : stroke)
        {
            QJsonObject pointObject;

            pointObject["x"] = point.x();
            pointObject["y"] = point.y();

            pointsArray.append(pointObject);
        }

        strokesArray.append(pointsArray);
    }

    json["strokes"] = strokesArray;

    // --------------------------------------------------------
    // Lines
    // --------------------------------------------------------

    QJsonArray linesArray;

    for (const QLine &line : lines)
    {
        QJsonObject lineObject;

        lineObject["x1"] = line.x1();
        lineObject["y1"] = line.y1();

        lineObject["x2"] = line.x2();
        lineObject["y2"] = line.y2();

        linesArray.append(lineObject);
    }

    json["lines"] = linesArray;

    return true;
}

// ============================================================
// LOAD FROM JSON
// ============================================================

bool BlueprintCanvas::loadFromJson(const QJsonObject &json)
{
    strokes.clear();
    lines.clear();

    // --------------------------------------------------------
    // Load strokes
    // --------------------------------------------------------

    QJsonArray strokesArray =
        json["strokes"].toArray();

    for (const QJsonValue &strokeValue : strokesArray)
    {
        QJsonArray pointsArray =
            strokeValue.toArray();

        QList<QPoint> stroke;

        for (const QJsonValue &pointValue : pointsArray)
        {
            QJsonObject pointObject =
                pointValue.toObject();

            int x =
                pointObject["x"].toInt();

            int y =
                pointObject["y"].toInt();

            stroke.append(
                QPoint(x, y)
            );
        }

        strokes.append(stroke);
    }

    // --------------------------------------------------------
    // Load lines
    // --------------------------------------------------------

    QJsonArray linesArray =
        json["lines"].toArray();

    for (const QJsonValue &lineValue : linesArray)
    {
        QJsonObject lineObject =
            lineValue.toObject();

        int x1 =
            lineObject["x1"].toInt();

        int y1 =
            lineObject["y1"].toInt();

        int x2 =
            lineObject["x2"].toInt();

        int y2 =
            lineObject["y2"].toInt();

        lines.append(
            QLine(
                x1,
                y1,
                x2,
                y2
            )
        );
    }

    drawing = false;

    update();

    return true;
}

// ============================================================
// Paint
// ============================================================

void BlueprintCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(
        QPainter::Antialiasing
    );

    painter.fillRect(
        rect(),
        QColor("#071A2B")
    );

    drawGrid(painter);

    drawAxes(painter);

    drawEngineeringMarks(painter);

    drawStrokes(painter);

    drawLines(painter);

    // --------------------------------------------------------
    // Line preview
    // --------------------------------------------------------

    if (activeTool == Tool::Line && drawing)
    {
        QPen previewPen(
            QColor("#7FDBFF"),
            2,
            Qt::DashLine
        );

        painter.setPen(previewPen);

        painter.drawLine(
            lineStart,
            lineEnd
        );
    }
}

// ============================================================
// Grid
// ============================================================

void BlueprintCanvas::drawGrid(QPainter &painter)
{
    const int smallGrid = 20;
    const int largeGrid = 100;

    painter.setPen(
        QPen(
            QColor("#103247"),
            1
        )
    );

    for (int x = 0; x <= width(); x += smallGrid)
    {
        painter.drawLine(
            x,
            0,
            x,
            height()
        );
    }

    for (int y = 0; y <= height(); y += smallGrid)
    {
        painter.drawLine(
            0,
            y,
            width(),
            y
        );
    }

    painter.setPen(
        QPen(
            QColor("#1A4357"),
            1
        )
    );

    for (int x = 0; x <= width(); x += largeGrid)
    {
        painter.drawLine(
            x,
            0,
            x,
            height()
        );
    }

    for (int y = 0; y <= height(); y += largeGrid)
    {
        painter.drawLine(
            0,
            y,
            width(),
            y
        );
    }
}

// ============================================================
// Axes
// ============================================================

void BlueprintCanvas::drawAxes(QPainter &painter)
{
    const int originX = 100;
    const int originY = 100;

    painter.setPen(
        QPen(
            QColor("#3A7895"),
            1
        )
    );

    painter.drawLine(
        originX,
        originY,
        width(),
        originY
    );

    painter.drawLine(
        originX,
        originY,
        originX,
        height()
    );

    painter.setBrush(
        QColor("#54C7F5")
    );

    painter.drawEllipse(
        originX - 3,
        originY - 3,
        6,
        6
    );

    painter.setPen(
        QColor("#5595B1")
    );

    painter.drawText(
        width() - 25,
        originY - 8,
        "X"
    );

    painter.drawText(
        originX + 8,
        20,
        "Y"
    );

    painter.drawText(
        originX + 8,
        originY + 18,
        "0"
    );
}

// ============================================================
// Engineering Marks
// ============================================================

void BlueprintCanvas::drawEngineeringMarks(QPainter &painter)
{
    painter.setPen(
        QPen(
            QColor("#24546B"),
            1
        )
    );

    painter.drawLine(
        30,
        30,
        80,
        30
    );

    painter.drawLine(
        30,
        30,
        30,
        80
    );

    painter.drawText(
        38,
        48,
        "REF"
    );
}

// ============================================================
// Draw Strokes
// ============================================================

void BlueprintCanvas::drawStrokes(QPainter &painter)
{
    QPen pen(
        QColor("#7FDBFF"),
        3
    );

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

// ============================================================
// Draw Lines
// ============================================================

void BlueprintCanvas::drawLines(QPainter &painter)
{
    QPen pen(
        QColor("#9BE7FF"),
        3
    );

    pen.setCapStyle(
        Qt::RoundCap
    );

    painter.setPen(pen);

    for (const QLine &line : lines)
    {
        painter.drawLine(line);
    }
}

// ============================================================
// Mouse Press
// ============================================================

void BlueprintCanvas::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;

    QPoint position =
        event->position().toPoint();

    // --------------------------------------------------------
    // DRAW
    // --------------------------------------------------------

    if (activeTool == Tool::Draw)
    {
        drawing = true;

        QList<QPoint> stroke;

        stroke.append(position);

        strokes.append(stroke);

        lastPoint = position;
    }

    // --------------------------------------------------------
    // LINE
    // --------------------------------------------------------

    else if (activeTool == Tool::Line)
    {
        drawing = true;

        lineStart = position;

        lineEnd = position;
    }

    update();
}

// ============================================================
// Mouse Move
// ============================================================

void BlueprintCanvas::mouseMoveEvent(QMouseEvent *event)
{
    QPoint position =
        event->position().toPoint();

    // --------------------------------------------------------
    // DRAW
    // --------------------------------------------------------

    if (activeTool == Tool::Draw && drawing)
    {
        if (!strokes.isEmpty())
        {
            strokes.last().append(position);
        }

        lastPoint = position;

        update();
    }

    // --------------------------------------------------------
    // LINE
    // --------------------------------------------------------

    else if (activeTool == Tool::Line && drawing)
    {
        lineEnd = position;

        update();
    }
}

// ============================================================
// Mouse Release
// ============================================================

void BlueprintCanvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;

    // --------------------------------------------------------
    // DRAW
    // --------------------------------------------------------

    if (activeTool == Tool::Draw)
    {
        drawing = false;
    }

    // --------------------------------------------------------
    // LINE
    // --------------------------------------------------------

    else if (activeTool == Tool::Line)
    {
        if (drawing)
        {
            lineEnd =
                event->position().toPoint();

            lines.append(
                QLine(
                    lineStart,
                    lineEnd
                )
            );
        }

        drawing = false;

        update();
    }
}