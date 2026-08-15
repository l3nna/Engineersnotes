#ifndef BLUEPRINTCANVAS_H
#define BLUEPRINTCANVAS_H

#include <QWidget>
#include <QList>
#include <QPoint>
#include <QLine>
#include <QRect>
#include <QString>
#include <QJsonObject>

class QPainter;
class QPaintEvent;
class QMouseEvent;
class QTextEdit;

class BlueprintCanvas : public QWidget
{
    Q_OBJECT

public:
    enum class Tool
    {
        Select,
        Draw,
        Line,
        Text
    };

    explicit BlueprintCanvas(QWidget *parent = nullptr);

    void setTool(Tool tool);
    Tool currentTool() const;

    void clearCanvas();

    bool saveToJson(QJsonObject &json) const;
    bool loadFromJson(const QJsonObject &json);

    QString selectedText() const;
    void setSelectedText(const QString &text);

signals:
    void textSelected(const QString &text);
    void editorChanged(QTextEdit *editor);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    struct TextBox
    {
        QRect rect;
        QString html;
    };

    void drawGrid(QPainter &painter);
    void drawBlueprintBorder(QPainter &painter);
    void drawEngineeringMarks(QPainter &painter);
    void drawStrokes(QPainter &painter);
    void drawLines(QPainter &painter);
    void drawTextBoxes(QPainter &painter);

    int textBoxAt(const QPoint &position) const;
    bool resizeHandleAt(const QPoint &position) const;

    void createTextBox(const QPoint &position);
    void startTextEditing(int index);
    void finishTextEditing();
    void updateInlineEditorGeometry();

    Tool activeTool = Tool::Select;

    bool drawing = false;
    bool resizingTextBox = false;

    QPoint lastPoint;
    QPoint lineStart;
    QPoint lineEnd;
    QPoint resizeStart;

    QRect resizeOriginalRect;

    QList<QList<QPoint>> strokes;
    QList<QLine> lines;
    QList<TextBox> textBoxes;

    int selectedTextIndex = -1;

    QTextEdit *inlineEditor = nullptr;

    QPoint hoverPosition;
};

#endif // BLUEPRINTCANVAS_H