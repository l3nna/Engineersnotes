#include "BlueprintCanvas.h"

#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QResizeEvent>

#include <QTextEdit>
#include <QTextDocument>
#include <QAbstractTextDocumentLayout>
#include <QTextCursor>

#include <QPen>
#include <QBrush>
#include <QFrame>
#include <QPalette>
#include <QFont>

#include <QtMath>

#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>

// ============================================================
// CONSTRUCTOR
// ============================================================

BlueprintCanvas::BlueprintCanvas(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setMinimumSize(400, 300);

    // ========================================================
    // ONE PERSISTENT INLINE EDITOR
    // ========================================================

    inlineEditor = new QTextEdit(this);

    inlineEditor->setAcceptRichText(true);
    inlineEditor->setFrameStyle(QFrame::NoFrame);

    inlineEditor->setStyleSheet(R"(
        QTextEdit {
            background: rgba(5, 20, 30, 235);
            color: #D9F4FF;
            border: 1px solid #63D9FF;
            border-radius: 5px;
            padding: 7px;
            selection-background-color: #17607A;
            selection-color: #FFFFFF;
            font-family: "Segoe UI";
            font-size: 14px;
        }

        QTextEdit:focus {
            border: 1px solid #7BE3FF;
        }

        QScrollBar:vertical {
            width: 7px;
            background: transparent;
        }

        QScrollBar::handle:vertical {
            background: #24596D;
            border-radius: 3px;
            min-height: 20px;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0px;
        }
    )");

    inlineEditor->hide();

    connect(
        inlineEditor,
        &QTextEdit::textChanged,
        this,
        [this]()
        {
            if (!inlineEditor)
                return;

            if (selectedTextIndex < 0 ||
                selectedTextIndex >= textBoxes.size())
            {
                return;
            }

            textBoxes[selectedTextIndex].html = inlineEditor->toHtml();

            emit textSelected(
                inlineEditor->toPlainText()
            );

            update();
        }
    );
}

// ============================================================
// TOOL
// ============================================================

void BlueprintCanvas::setTool(Tool tool)
{
    if (activeTool == tool)
        return;

    finishTextEditing();

    drawing = false;
    resizingTextBox = false;

    unsetCursor();

    activeTool = tool;

    update();
}

BlueprintCanvas::Tool BlueprintCanvas::currentTool() const
{
    return activeTool;
}

// ============================================================
// CLEAR
// ============================================================

void BlueprintCanvas::clearCanvas()
{
    finishTextEditing();

    strokes.clear();
    lines.clear();
    textBoxes.clear();

    selectedTextIndex = -1;

    drawing = false;
    resizingTextBox = false;

    unsetCursor();

    update();
}

// ============================================================
// PAINT
// ============================================================

void BlueprintCanvas::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(
        QPainter::Antialiasing,
        true
    );

    painter.fillRect(
        rect(),
        QColor("#061923")
    );

    drawGrid(painter);
    drawBlueprintBorder(painter);
    drawEngineeringMarks(painter);
    drawStrokes(painter);
    drawLines(painter);
    drawTextBoxes(painter);

    // ========================================================
    // LINE PREVIEW
    // ========================================================

    if (drawing && activeTool == Tool::Line)
    {
        QPen previewPen(
            QColor("#8DE7FF")
        );

        previewPen.setWidth(2);
        previewPen.setStyle(Qt::DashLine);

        painter.setPen(previewPen);

        painter.drawLine(
            lineStart,
            lineEnd
        );
    }
}

// ============================================================
// GRID
// ============================================================

void BlueprintCanvas::drawGrid(QPainter &painter)
{
    painter.save();

    const int smallGrid = 20;
    const int majorGrid = 100;

    QPen smallPen(
        QColor("#0C2E3C")
    );

    QPen majorPen(
        QColor("#174351")
    );

    for (int x = 0; x <= width(); x += smallGrid)
    {
        painter.setPen(
            x % majorGrid == 0
                ? majorPen
                : smallPen
        );

        painter.drawLine(
            x,
            0,
            x,
            height()
        );
    }

    for (int y = 0; y <= height(); y += smallGrid)
    {
        painter.setPen(
            y % majorGrid == 0
                ? majorPen
                : smallPen
        );

        painter.drawLine(
            0,
            y,
            width(),
            y
        );
    }

    painter.restore();
}

// ============================================================
// BORDER
// ============================================================

void BlueprintCanvas::drawBlueprintBorder(QPainter &painter)
{
    painter.save();

    QPen borderPen(
        QColor("#286276")
    );

    borderPen.setWidth(1);

    painter.setPen(borderPen);
    painter.setBrush(Qt::NoBrush);

    painter.drawRect(
        rect().adjusted(
            8,
            8,
            -9,
            -9
        )
    );

    QPen innerPen(
        QColor("#123A49")
    );

    innerPen.setWidth(1);
    innerPen.setStyle(Qt::DashLine);

    painter.setPen(innerPen);

    painter.drawRect(
        rect().adjusted(
            15,
            15,
            -16,
            -16
        )
    );

    painter.restore();
}

// ============================================================
// ENGINEERING MARKS
// ============================================================

void BlueprintCanvas::drawEngineeringMarks(QPainter &painter)
{
    painter.save();

    QPen pen(
        QColor("#2C687B")
    );

    pen.setWidth(1);

    painter.setPen(pen);

    const int spacing = 100;

    for (int x = spacing; x < width(); x += spacing)
    {
        painter.drawLine(
            x,
            8,
            x,
            16
        );

        painter.drawLine(
            x,
            height() - 16,
            x,
            height() - 8
        );
    }

    for (int y = spacing; y < height(); y += spacing)
    {
        painter.drawLine(
            8,
            y,
            16,
            y
        );

        painter.drawLine(
            width() - 16,
            y,
            width() - 8,
            y
        );
    }

    painter.restore();
}

// ============================================================
// STROKES
// ============================================================

void BlueprintCanvas::drawStrokes(QPainter &painter)
{
    painter.save();

    QPen pen(
        QColor("#75D9F4")
    );

    pen.setWidth(2);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);

    painter.setPen(pen);

    for (const QList<QPoint> &stroke : strokes)
    {
        if (stroke.size() == 1)
        {
            painter.drawPoint(
                stroke.first()
            );

            continue;
        }

        for (int i = 1; i < stroke.size(); ++i)
        {
            painter.drawLine(
                stroke[i - 1],
                stroke[i]
            );
        }
    }

    painter.restore();
}

// ============================================================
// LINES
// ============================================================

void BlueprintCanvas::drawLines(QPainter &painter)
{
    painter.save();

    QPen pen(
        QColor("#75D9F4")
    );

    pen.setWidth(2);
    pen.setCapStyle(Qt::RoundCap);

    painter.setPen(pen);

    for (const QLine &line : lines)
    {
        painter.drawLine(line);
    }

    painter.restore();
}

// ============================================================
// TEXT BOXES
// ============================================================

void BlueprintCanvas::drawTextBoxes(QPainter &painter)
{
    painter.save();

    for (int i = 0; i < textBoxes.size(); ++i)
    {
        const TextBox &box = textBoxes[i];
        const QRect r = box.rect;

        const bool selected =
            i == selectedTextIndex;

        // ====================================================
        // BOX
        // ====================================================

        QPen border(
            selected
                ? QColor("#70DEFF")
                : QColor("#285E72")
        );

        border.setWidth(
            selected ? 2 : 1
        );

        painter.setPen(border);

        painter.setBrush(
            QColor(
                5,
                20,
                30,
                selected ? 225 : 190
            )
        );

        painter.drawRoundedRect(
            r,
            6,
            6
        );

        // ====================================================
        // TEXT
        // ====================================================

        const bool editorVisible =
            inlineEditor &&
            i == selectedTextIndex &&
            !inlineEditor->isHidden();

        if (!editorVisible)
        {
            QTextDocument document;

            if (box.html.isEmpty())
            {
                document.setPlainText("");
            }
            else
            {
                document.setHtml(
                    box.html
                );
            }

            document.setTextWidth(
                qMax(
                    20,
                    r.width() - 16
                )
            );

            QAbstractTextDocumentLayout::PaintContext context;

            context.palette.setColor(
                QPalette::Text,
                QColor("#C8E8F5")
            );

            painter.save();

            painter.translate(
                r.topLeft() +
                QPoint(8, 6)
            );

            document.documentLayout()->draw(
                &painter,
                context
            );

            painter.restore();
        }

        // ====================================================
        // RESIZE HANDLE
        // ====================================================

        if (selected)
        {
            const int handleSize = 9;

            painter.setPen(Qt::NoPen);

            painter.setBrush(
                QColor("#72E0FF")
            );

            painter.drawRoundedRect(
                r.right() - handleSize,
                r.bottom() - handleSize,
                handleSize,
                handleSize,
                2,
                2
            );
        }
    }

    painter.restore();
}

// ============================================================
// HIT TEST
// ============================================================

int BlueprintCanvas::textBoxAt(
    const QPoint &position
) const
{
    for (int i = textBoxes.size() - 1;
         i >= 0;
         --i)
    {
        if (textBoxes[i].rect.contains(position))
        {
            return i;
        }
    }

    return -1;
}

// ============================================================
// RESIZE HANDLE
// ============================================================

bool BlueprintCanvas::resizeHandleAt(
    const QPoint &position
) const
{
    if (selectedTextIndex < 0 ||
        selectedTextIndex >= textBoxes.size())
    {
        return false;
    }

    const QRect r =
        textBoxes[selectedTextIndex].rect;

    QRect handle(
        r.right() - 18,
        r.bottom() - 18,
        36,
        36
    );

    return handle.contains(position);
}

// ============================================================
// CREATE TEXT
// ============================================================

void BlueprintCanvas::createTextBox(
    const QPoint &position
)
{
    TextBox box;

    const int boxWidth = 240;
    const int boxHeight = 90;

    const int maxX =
        qMax(
            20,
            width() - boxWidth - 20
        );

    const int maxY =
        qMax(
            20,
            height() - boxHeight - 20
        );

    const int x =
        qBound(
            20,
            position.x(),
            maxX
        );

    const int y =
        qBound(
            20,
            position.y(),
            maxY
        );

    box.rect = QRect(
        x,
        y,
        boxWidth,
        boxHeight
    );

    box.html =
        "<p style=\"margin:0;\">"
        "Type here..."
        "</p>";

    textBoxes.append(box);

    selectedTextIndex =
        textBoxes.size() - 1;

    startTextEditing(
        selectedTextIndex
    );
}

// ============================================================
// START TEXT EDITING
// ============================================================

void BlueprintCanvas::startTextEditing(
    int index
)
{
    if (index < 0 ||
        index >= textBoxes.size() ||
        !inlineEditor)
    {
        return;
    }

    selectedTextIndex = index;

    inlineEditor->blockSignals(true);

    inlineEditor->setHtml(
        textBoxes[index].html
    );

    inlineEditor->blockSignals(false);

    updateInlineEditorGeometry();

    inlineEditor->show();
    inlineEditor->raise();

    inlineEditor->setFocus(
        Qt::MouseFocusReason
    );

    QTextDocument document;

    document.setHtml(
        textBoxes[index].html
    );

    if (document.toPlainText().trimmed() ==
        "Type here...")
    {
        inlineEditor->selectAll();
    }

    emit editorChanged(
        inlineEditor
    );

    emit textSelected(
        inlineEditor->toPlainText()
    );

    update();
}

// ============================================================
// FINISH TEXT EDITING
// ============================================================

void BlueprintCanvas::finishTextEditing()
{
    if (!inlineEditor)
        return;

    if (selectedTextIndex >= 0 &&
        selectedTextIndex < textBoxes.size())
    {
        textBoxes[selectedTextIndex].html =
            inlineEditor->toHtml();
    }

    inlineEditor->hide();

    emit editorChanged(nullptr);

    update();
}

// ============================================================
// EDITOR GEOMETRY
// ============================================================

void BlueprintCanvas::updateInlineEditorGeometry()
{
    if (!inlineEditor ||
        selectedTextIndex < 0 ||
        selectedTextIndex >= textBoxes.size())
    {
        return;
    }

    inlineEditor->setGeometry(
        textBoxes[selectedTextIndex]
            .rect
            .adjusted(
                2,
                2,
                -2,
                -2
            )
    );
}

// ============================================================
// RESIZE EVENT
// ============================================================

void BlueprintCanvas::resizeEvent(
    QResizeEvent *event
)
{
    QWidget::resizeEvent(event);

    updateInlineEditorGeometry();
}

// ============================================================
// MOUSE PRESS
// ============================================================

void BlueprintCanvas::mousePressEvent(
    QMouseEvent *event
)
{
    const QPoint position =
        event->position().toPoint();

    // ========================================================
    // RESIZE
    // ========================================================

    if (selectedTextIndex >= 0 &&
        resizeHandleAt(position))
    {
        finishTextEditing();

        resizingTextBox = true;

        resizeStart = position;

        resizeOriginalRect =
            textBoxes[selectedTextIndex].rect;

        setCursor(
            Qt::SizeFDiagCursor
        );

        event->accept();

        return;
    }

    // ========================================================
    // TEXT TOOL
    // ========================================================

    if (activeTool == Tool::Text)
    {
        const int index =
            textBoxAt(position);

        if (index >= 0)
        {
            startTextEditing(index);

            event->accept();

            return;
        }

        createTextBox(position);

        event->accept();

        return;
    }

    // ========================================================
    // SELECT
    // ========================================================

    if (activeTool == Tool::Select)
    {
        const int index =
            textBoxAt(position);

        if (index >= 0)
        {
            startTextEditing(index);

            event->accept();

            return;
        }

        finishTextEditing();

        selectedTextIndex = -1;

        update();

        event->accept();

        return;
    }

    // ========================================================
    // DRAW
    // ========================================================

    if (activeTool == Tool::Draw)
    {
        finishTextEditing();

        selectedTextIndex = -1;

        drawing = true;

        lastPoint = position;

        strokes.append(
            QList<QPoint>()
        );

        strokes.last().append(
            position
        );

        update();

        event->accept();

        return;
    }

    // ========================================================
    // LINE
    // ========================================================

    if (activeTool == Tool::Line)
    {
        finishTextEditing();

        selectedTextIndex = -1;

        drawing = true;

        lineStart = position;
        lineEnd = position;

        update();

        event->accept();

        return;
    }

    QWidget::mousePressEvent(event);
}

// ============================================================
// MOUSE MOVE
// ============================================================

void BlueprintCanvas::mouseMoveEvent(
    QMouseEvent *event
)
{
    const QPoint position =
        event->position().toPoint();

    hoverPosition = position;

    // ========================================================
    // RESIZE
    // ========================================================

    if (resizingTextBox &&
        selectedTextIndex >= 0 &&
        selectedTextIndex < textBoxes.size())
    {
        const QPoint delta =
            position - resizeStart;

        QRect r =
            resizeOriginalRect;

        const int newWidth =
            qMax(
                120,
                resizeOriginalRect.width() +
                delta.x()
            );

        const int newHeight =
            qMax(
                50,
                resizeOriginalRect.height() +
                delta.y()
            );

        r.setWidth(newWidth);
        r.setHeight(newHeight);

        if (r.right() > width() - 10)
        {
            r.setRight(
                width() - 10
            );
        }

        if (r.bottom() > height() - 10)
        {
            r.setBottom(
                height() - 10
            );
        }

        textBoxes[selectedTextIndex].rect =
            r;

        updateInlineEditorGeometry();

        update();

        event->accept();

        return;
    }

    // ========================================================
    // RESIZE CURSOR
    // ========================================================

    if (selectedTextIndex >= 0 &&
        resizeHandleAt(position))
    {
        setCursor(
            Qt::SizeFDiagCursor
        );
    }
    else
    {
        unsetCursor();
    }

    // ========================================================
    // NOTHING DRAWING
    // ========================================================

    if (!drawing)
    {
        QWidget::mouseMoveEvent(event);

        return;
    }

    // ========================================================
    // FREE DRAW
    // ========================================================

    if (activeTool == Tool::Draw)
    {
        if (strokes.isEmpty())
            return;

        strokes.last().append(
            position
        );

        lastPoint = position;

        update();

        event->accept();

        return;
    }

    // ========================================================
    // LINE
    // ========================================================

    if (activeTool == Tool::Line)
    {
        lineEnd = position;

        update();

        event->accept();

        return;
    }
}

// ============================================================
// MOUSE RELEASE
// ============================================================

void BlueprintCanvas::mouseReleaseEvent(
    QMouseEvent *event
)
{
    if (resizingTextBox)
    {
        resizingTextBox = false;

        unsetCursor();

        update();

        event->accept();

        return;
    }

    if (!drawing)
    {
        QWidget::mouseReleaseEvent(event);

        return;
    }

    drawing = false;

    if (activeTool == Tool::Line)
    {
        if (lineStart != lineEnd)
        {
            lines.append(
                QLine(
                    lineStart,
                    lineEnd
                )
            );
        }
    }

    update();

    event->accept();
}

// ============================================================
// LEAVE
// ============================================================

void BlueprintCanvas::leaveEvent(
    QEvent *event
)
{
    Q_UNUSED(event);

    unsetCursor();
}

// ============================================================
// TEXT ACCESS
// ============================================================

QString BlueprintCanvas::selectedText() const
{
    if (selectedTextIndex < 0 ||
        selectedTextIndex >= textBoxes.size())
    {
        return QString();
    }

    if (inlineEditor &&
        !inlineEditor->isHidden())
    {
        return inlineEditor->toPlainText();
    }

    QTextDocument document;

    document.setHtml(
        textBoxes[selectedTextIndex].html
    );

    return document.toPlainText();
}

// ============================================================
// SET SELECTED TEXT
// ============================================================

void BlueprintCanvas::setSelectedText(
    const QString &text
)
{
    if (selectedTextIndex < 0 ||
        selectedTextIndex >= textBoxes.size())
    {
        return;
    }

    if (inlineEditor &&
        !inlineEditor->isHidden())
    {
        QTextCursor cursor =
            inlineEditor->textCursor();

        cursor.insertText(text);

        inlineEditor->setTextCursor(
            cursor
        );

        return;
    }

    textBoxes[selectedTextIndex].html =
        "<p style=\"margin:0;\">" +
        text.toHtmlEscaped() +
        "</p>";

    update();
}

// ============================================================
// SAVE
// ============================================================

bool BlueprintCanvas::saveToJson(
    QJsonObject &json
) const
{
    QJsonArray textArray;

    for (const TextBox &box : textBoxes)
    {
        QJsonObject object;

        object["x"] =
            box.rect.x();

        object["y"] =
            box.rect.y();

        object["width"] =
            box.rect.width();

        object["height"] =
            box.rect.height();

        object["html"] =
            box.html;

        QTextDocument document;

        document.setHtml(
            box.html
        );

        object["text"] =
            document.toPlainText();

        textArray.append(object);
    }

    json["textBoxes"] =
        textArray;

    // ========================================================
    // LINES
    // ========================================================

    QJsonArray lineArray;

    for (const QLine &line : lines)
    {
        QJsonObject object;

        object["x1"] =
            line.x1();

        object["y1"] =
            line.y1();

        object["x2"] =
            line.x2();

        object["y2"] =
            line.y2();

        lineArray.append(object);
    }

    json["lines"] =
        lineArray;

    // ========================================================
    // FREE DRAWING
    // ========================================================

    QJsonArray strokeArray;

    for (const QList<QPoint> &stroke : strokes)
    {
        QJsonArray pointArray;

        for (const QPoint &point : stroke)
        {
            QJsonObject pointObject;

            pointObject["x"] =
                point.x();

            pointObject["y"] =
                point.y();

            pointArray.append(
                pointObject
            );
        }

        strokeArray.append(
            pointArray
        );
    }

    json["strokes"] =
        strokeArray;

    return true;
}

// ============================================================
// LOAD
// ============================================================

bool BlueprintCanvas::loadFromJson(
    const QJsonObject &json
)
{
    finishTextEditing();

    strokes.clear();
    lines.clear();
    textBoxes.clear();

    selectedTextIndex = -1;

    // ========================================================
    // TEXT BOXES
    // ========================================================

    const QJsonArray textArray =
        json["textBoxes"].toArray();

    for (const QJsonValue &value : textArray)
    {
        const QJsonObject object =
            value.toObject();

        TextBox box;

        box.rect =
            QRect(
                object["x"].toInt(),
                object["y"].toInt(),
                object["width"].toInt(),
                object["height"].toInt()
            );

        if (object.contains("html") &&
            object["html"].isString())
        {
            box.html =
                object["html"].toString();
        }
        else
        {
            const QString oldText =
                object["text"].toString();

            box.html =
                "<p style=\"margin:0;\">" +
                oldText.toHtmlEscaped() +
                "</p>";
        }

        textBoxes.append(box);
    }

    // ========================================================
    // LINES
    // ========================================================

    const QJsonArray lineArray =
        json["lines"].toArray();

    for (const QJsonValue &value : lineArray)
    {
        const QJsonObject object =
            value.toObject();

        lines.append(
            QLine(
                object["x1"].toInt(),
                object["y1"].toInt(),
                object["x2"].toInt(),
                object["y2"].toInt()
            )
        );
    }

    // ========================================================
    // STROKES
    // ========================================================

    const QJsonArray strokeArray =
        json["strokes"].toArray();

    for (const QJsonValue &strokeValue : strokeArray)
    {
        const QJsonArray pointArray =
            strokeValue.toArray();

        QList<QPoint> stroke;

        for (const QJsonValue &pointValue : pointArray)
        {
            const QJsonObject point =
                pointValue.toObject();

            stroke.append(
                QPoint(
                    point["x"].toInt(),
                    point["y"].toInt()
                )
            );
        }

        if (!stroke.isEmpty())
        {
            strokes.append(stroke);
        }
    }

    update();

    return true;
}