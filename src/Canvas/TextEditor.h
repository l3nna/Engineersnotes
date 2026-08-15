#ifndef TEXTEDITOR_H
#define TEXTEDITOR_H

#include <QWidget>
#include <QTextCharFormat>

class QTextEdit;
class QLabel;
class QComboBox;
class QSpinBox;
class QToolButton;

class TextEditor : public QWidget
{
    Q_OBJECT

public:
    explicit TextEditor(QWidget *parent = nullptr);

    void setEditor(QTextEdit *editor);
    void setEnabledForText(bool enabled);

signals:
    void formattingChanged();

private:
    void setupUi();
    void setupConnections();

    void applyFormat(
        const QTextCharFormat &format
    );

    void updateToolbarFromSelection();

    void chooseTextColor();
    void chooseHighlightColor();

    void clearFormatting();

    void copyFormatting();
    void pasteFormatting();

    void setAlignment(
        Qt::Alignment alignment
    );

    void setHeading(
        const QString &style
    );

    void insertBulletList();
    void insertNumberedList();

    QTextEdit *editor = nullptr;

    QLabel *titleLabel = nullptr;

    QComboBox *fontCombo = nullptr;
    QSpinBox *fontSize = nullptr;

    QToolButton *boldButton = nullptr;
    QToolButton *italicButton = nullptr;
    QToolButton *underlineButton = nullptr;
    QToolButton *strikeButton = nullptr;

    QToolButton *subscriptButton = nullptr;
    QToolButton *superscriptButton = nullptr;

    QToolButton *textColorButton = nullptr;
    QToolButton *highlightButton = nullptr;

    QToolButton *leftButton = nullptr;
    QToolButton *centerButton = nullptr;
    QToolButton *rightButton = nullptr;

    QToolButton *bulletButton = nullptr;
    QToolButton *numberButton = nullptr;

    QComboBox *styleCombo = nullptr;

    QToolButton *clearButton = nullptr;
    QToolButton *formatPainterButton = nullptr;

    QToolButton *todoButton = nullptr;
    QToolButton *importantButton = nullptr;
    QToolButton *questionButton = nullptr;

    QTextCharFormat copiedFormat;

    bool hasCopiedFormat = false;
    bool updatingToolbar = false;
};

#endif // TEXTEDITOR_H