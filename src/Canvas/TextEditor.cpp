#include "TextEditor.h"

#include <QComboBox>
#include <QFontDatabase>

#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QToolButton>

#include <QTextEdit>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextBlockFormat>
#include <QTextListFormat>
#include <QTextList>

#include <QColorDialog>
#include <QSignalBlocker>
#include <QPalette>
#include <QAbstractTextDocumentLayout>

// ============================================================
// CONSTRUCTOR
// ============================================================

TextEditor::TextEditor(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("textEditor");

    setupUi();
    setupConnections();

    setEnabledForText(false);
}

// ============================================================
// SET EDITOR
// ============================================================

void TextEditor::setEditor(
    QTextEdit *newEditor
)
{
    // --------------------------------------------------------
    // Same editor - just refresh toolbar
    // --------------------------------------------------------

    if (editor == newEditor)
    {
        setEnabledForText(
            editor != nullptr
        );

        updateToolbarFromSelection();

        return;
    }

    // --------------------------------------------------------
    // Disconnect old editor
    // --------------------------------------------------------

    if (editor)
    {
        disconnect(
            editor,
            nullptr,
            this,
            nullptr
        );
    }

    editor = newEditor;

    // --------------------------------------------------------
    // No editor
    // --------------------------------------------------------

    if (!editor)
    {
        setEnabledForText(false);

        return;
    }

    // --------------------------------------------------------
    // Connect editor
    // --------------------------------------------------------

    connect(
        editor,
        &QTextEdit::cursorPositionChanged,
        this,
        [this]()
        {
            updateToolbarFromSelection();
        }
    );

    connect(
        editor,
        &QTextEdit::selectionChanged,
        this,
        [this]()
        {
            updateToolbarFromSelection();
        }
    );

    connect(
        editor,
        &QTextEdit::textChanged,
        this,
        [this]()
        {
            updateToolbarFromSelection();

            emit formattingChanged();
        }
    );

    setEnabledForText(true);

    updateToolbarFromSelection();
}

// ============================================================
// ENABLE / DISABLE
// ============================================================

void TextEditor::setEnabledForText(
    bool enabled
)
{
    QWidget *widgets[] =
    {
        fontCombo,
        fontSize,

        boldButton,
        italicButton,
        underlineButton,
        strikeButton,

        subscriptButton,
        superscriptButton,

        textColorButton,
        highlightButton,

        leftButton,
        centerButton,
        rightButton,

        bulletButton,
        numberButton,

        styleCombo,

        clearButton,
        formatPainterButton,

        todoButton,
        importantButton,
        questionButton
    };

    for (QWidget *widget : widgets)
    {
        if (widget)
        {
            widget->setEnabled(enabled);
        }
    }
}

// ============================================================
// UI
// ============================================================

void TextEditor::setupUi()
{
    QVBoxLayout *mainLayout =
        new QVBoxLayout(this);

    mainLayout->setContentsMargins(
        16,
        16,
        16,
        16
    );

    mainLayout->setSpacing(12);

    // ========================================================
    // HEADER
    // ========================================================

    titleLabel =
        new QLabel(
            "TEXT PROPERTIES",
            this
        );

    titleLabel->setObjectName(
        "textEditorTitle"
    );

    mainLayout->addWidget(
        titleLabel
    );

    QLabel *hint =
        new QLabel(
            "Select text on the blueprint to edit its properties.",
            this
        );

    hint->setObjectName(
        "textEditorHint"
    );

    hint->setWordWrap(true);

    mainLayout->addWidget(hint);

    // ========================================================
    // FONT
    // ========================================================

    QLabel *fontSection =
        new QLabel(
            "CHARACTER",
            this
        );

    fontSection->setObjectName(
        "editorSection"
    );

    mainLayout->addWidget(
        fontSection
    );

    QHBoxLayout *fontLayout =
        new QHBoxLayout();

    fontLayout->setSpacing(6);

    fontCombo =
        new QComboBox(this);

    fontCombo->addItems(
        QFontDatabase::families()
    );

    int segoeIndex =
        fontCombo->findText(
            "Segoe UI"
        );

    if (segoeIndex >= 0)
    {
        fontCombo->setCurrentIndex(
            segoeIndex
        );
    }

    fontSize =
        new QSpinBox(this);

    fontSize->setRange(
        6,
        96
    );

    fontSize->setValue(14);

    fontSize->setSuffix(
        " pt"
    );

    fontLayout->addWidget(
        fontCombo,
        1
    );

    fontLayout->addWidget(
        fontSize
    );

    mainLayout->addLayout(
        fontLayout
    );

    // ========================================================
    // CHARACTER FORMAT
    // ========================================================

    QHBoxLayout *characterLayout =
        new QHBoxLayout();

    characterLayout->setSpacing(5);

    boldButton =
        new QToolButton(this);

    italicButton =
        new QToolButton(this);

    underlineButton =
        new QToolButton(this);

    strikeButton =
        new QToolButton(this);

    subscriptButton =
        new QToolButton(this);

    superscriptButton =
        new QToolButton(this);

    boldButton->setText("B");
    italicButton->setText("I");
    underlineButton->setText("U");
    strikeButton->setText("S");

    subscriptButton->setText("X₂");
    superscriptButton->setText("X²");

    boldButton->setCheckable(true);
    italicButton->setCheckable(true);
    underlineButton->setCheckable(true);
    strikeButton->setCheckable(true);

    subscriptButton->setCheckable(true);
    superscriptButton->setCheckable(true);

    characterLayout->addWidget(
        boldButton
    );

    characterLayout->addWidget(
        italicButton
    );

    characterLayout->addWidget(
        underlineButton
    );

    characterLayout->addWidget(
        strikeButton
    );

    characterLayout->addSpacing(5);

    characterLayout->addWidget(
        subscriptButton
    );

    characterLayout->addWidget(
        superscriptButton
    );

    mainLayout->addLayout(
        characterLayout
    );

    // ========================================================
    // COLORS
    // ========================================================

    QHBoxLayout *colorLayout =
        new QHBoxLayout();

    colorLayout->setSpacing(6);

    textColorButton =
        new QToolButton(this);

    highlightButton =
        new QToolButton(this);

    textColorButton->setText(
        "Text Color"
    );

    highlightButton->setText(
        "Highlight"
    );

    colorLayout->addWidget(
        textColorButton,
        1
    );

    colorLayout->addWidget(
        highlightButton,
        1
    );

    mainLayout->addLayout(
        colorLayout
    );

    // ========================================================
    // PARAGRAPH
    // ========================================================

    QLabel *paragraphSection =
        new QLabel(
            "PARAGRAPH",
            this
        );

    paragraphSection->setObjectName(
        "editorSection"
    );

    mainLayout->addWidget(
        paragraphSection
    );

    QGridLayout *paragraphLayout =
        new QGridLayout();

    paragraphLayout->setSpacing(5);

    leftButton =
        new QToolButton(this);

    centerButton =
        new QToolButton(this);

    rightButton =
        new QToolButton(this);

    bulletButton =
        new QToolButton(this);

    numberButton =
        new QToolButton(this);

    leftButton->setText("Left");
    centerButton->setText("Center");
    rightButton->setText("Right");

    bulletButton->setText("• List");
    numberButton->setText("1. List");

    paragraphLayout->addWidget(
        leftButton,
        0,
        0
    );

    paragraphLayout->addWidget(
        centerButton,
        0,
        1
    );

    paragraphLayout->addWidget(
        rightButton,
        0,
        2
    );

    paragraphLayout->addWidget(
        bulletButton,
        1,
        0,
        1,
        2
    );

    paragraphLayout->addWidget(
        numberButton,
        1,
        2
    );

    mainLayout->addLayout(
        paragraphLayout
    );

    // ========================================================
    // STYLE
    // ========================================================

    QLabel *styleSection =
        new QLabel(
            "STYLE",
            this
        );

    styleSection->setObjectName(
        "editorSection"
    );

    mainLayout->addWidget(
        styleSection
    );

    styleCombo =
        new QComboBox(this);

    styleCombo->addItems(
        {
            "Normal",
            "Title",
            "Heading 1",
            "Heading 2",
            "Page Title"
        }
    );

    mainLayout->addWidget(
        styleCombo
    );

    // ========================================================
    // TOOLS
    // ========================================================

    QLabel *toolsSection =
        new QLabel(
            "TOOLS",
            this
        );

    toolsSection->setObjectName(
        "editorSection"
    );

    mainLayout->addWidget(
        toolsSection
    );

    QHBoxLayout *toolsLayout =
        new QHBoxLayout();

    toolsLayout->setSpacing(6);

    clearButton =
        new QToolButton(this);

    formatPainterButton =
        new QToolButton(this);

    clearButton->setText(
        "Clear"
    );

    formatPainterButton->setText(
        "Format Painter"
    );

    toolsLayout->addWidget(
        clearButton
    );

    toolsLayout->addWidget(
        formatPainterButton,
        1
    );

    mainLayout->addLayout(
        toolsLayout
    );

    // ========================================================
    // ENGINEERING TAGS
    // ========================================================

    QLabel *tagsSection =
        new QLabel(
            "ENGINEERING TAGS",
            this
        );

    tagsSection->setObjectName(
        "editorSection"
    );

    mainLayout->addWidget(
        tagsSection
    );

    QGridLayout *tagLayout =
        new QGridLayout();

    tagLayout->setSpacing(5);

    todoButton =
        new QToolButton(this);

    importantButton =
        new QToolButton(this);

    questionButton =
        new QToolButton(this);

    todoButton->setText(
        "☐ To Do"
    );

    importantButton->setText(
        "⚠ Important"
    );

    questionButton->setText(
        "? Question"
    );

    tagLayout->addWidget(
        todoButton,
        0,
        0
    );

    tagLayout->addWidget(
        importantButton,
        0,
        1
    );

    tagLayout->addWidget(
        questionButton,
        1,
        0,
        1,
        2
    );

    mainLayout->addLayout(
        tagLayout
    );

    mainLayout->addStretch();
}

// ============================================================
// CONNECTIONS
// ============================================================

void TextEditor::setupConnections()
{
    // --------------------------------------------------------
    // Font
    // --------------------------------------------------------

    connect(
        fontCombo,
        &QComboBox::currentTextChanged,
        this,
        [this](const QString &font)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setFontFamily(font);

            applyFormat(format);
        }
    );

    connect(
        fontSize,
        qOverload<int>(
            &QSpinBox::valueChanged
        ),
        this,
        [this](int size)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setFontPointSize(
                size
            );

            applyFormat(format);
        }
    );

    // --------------------------------------------------------
    // Character buttons
    // --------------------------------------------------------

    connect(
        boldButton,
        &QToolButton::toggled,
        this,
        [this](bool checked)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setFontWeight(
                checked
                    ? QFont::Bold
                    : QFont::Normal
            );

            applyFormat(format);
        }
    );

    connect(
        italicButton,
        &QToolButton::toggled,
        this,
        [this](bool checked)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setFontItalic(
                checked
            );

            applyFormat(format);
        }
    );

    connect(
        underlineButton,
        &QToolButton::toggled,
        this,
        [this](bool checked)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setFontUnderline(
                checked
            );

            applyFormat(format);
        }
    );

    connect(
        strikeButton,
        &QToolButton::toggled,
        this,
        [this](bool checked)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setFontStrikeOut(
                checked
            );

            applyFormat(format);
        }
    );

    connect(
        subscriptButton,
        &QToolButton::toggled,
        this,
        [this](bool checked)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setVerticalAlignment(
                checked
                    ? QTextCharFormat::AlignSubScript
                    : QTextCharFormat::AlignNormal
            );

            applyFormat(format);
        }
    );

    connect(
        superscriptButton,
        &QToolButton::toggled,
        this,
        [this](bool checked)
        {
            if (updatingToolbar || !editor)
                return;

            QTextCharFormat format;

            format.setVerticalAlignment(
                checked
                    ? QTextCharFormat::AlignSuperScript
                    : QTextCharFormat::AlignNormal
            );

            applyFormat(format);
        }
    );

    // --------------------------------------------------------
    // Colors
    // --------------------------------------------------------

    connect(
        textColorButton,
        &QToolButton::clicked,
        this,
        &TextEditor::chooseTextColor
    );

    connect(
        highlightButton,
        &QToolButton::clicked,
        this,
        &TextEditor::chooseHighlightColor
    );

    // --------------------------------------------------------
    // Alignment
    // --------------------------------------------------------

    connect(
        leftButton,
        &QToolButton::clicked,
        this,
        [this]()
        {
            setAlignment(
                Qt::AlignLeft
            );
        }
    );

    connect(
        centerButton,
        &QToolButton::clicked,
        this,
        [this]()
        {
            setAlignment(
                Qt::AlignCenter
            );
        }
    );

    connect(
        rightButton,
        &QToolButton::clicked,
        this,
        [this]()
        {
            setAlignment(
                Qt::AlignRight
            );
        }
    );

    // --------------------------------------------------------
    // Lists
    // --------------------------------------------------------

    connect(
        bulletButton,
        &QToolButton::clicked,
        this,
        &TextEditor::insertBulletList
    );

    connect(
        numberButton,
        &QToolButton::clicked,
        this,
        &TextEditor::insertNumberedList
    );

    // --------------------------------------------------------
    // Style
    // --------------------------------------------------------

    connect(
        styleCombo,
        &QComboBox::currentTextChanged,
        this,
        [this](const QString &style)
        {
            if (updatingToolbar || !editor)
                return;

            setHeading(style);
        }
    );

    // --------------------------------------------------------
    // Clear
    // --------------------------------------------------------

    connect(
        clearButton,
        &QToolButton::clicked,
        this,
        &TextEditor::clearFormatting
    );

    // --------------------------------------------------------
    // Format painter
    // --------------------------------------------------------

    connect(
        formatPainterButton,
        &QToolButton::clicked,
        this,
        [this]()
        {
            if (hasCopiedFormat)
            {
                pasteFormatting();
            }
            else
            {
                copyFormatting();
            }
        }
    );

    // --------------------------------------------------------
    // Engineering tags
    // --------------------------------------------------------

    connect(
        todoButton,
        &QToolButton::clicked,
        this,
        [this]()
        {
            if (!editor)
                return;

            QTextCursor cursor =
                editor->textCursor();

            cursor.insertText(
                "☐ To Do "
            );

            editor->setTextCursor(
                cursor
            );
        }
    );

    connect(
        importantButton,
        &QToolButton::clicked,
        this,
        [this]()
        {
            if (!editor)
                return;

            QTextCursor cursor =
                editor->textCursor();

            cursor.insertText(
                "⚠ Important "
            );

            editor->setTextCursor(
                cursor
            );
        }
    );

    connect(
        questionButton,
        &QToolButton::clicked,
        this,
        [this]()
        {
            if (!editor)
                return;

            QTextCursor cursor =
                editor->textCursor();

            cursor.insertText(
                "? Question "
            );

            editor->setTextCursor(
                cursor
            );
        }
    );
}

// ============================================================
// APPLY FORMAT
// ============================================================

void TextEditor::applyFormat(
    const QTextCharFormat &format
)
{
    if (!editor)
        return;

    QTextCursor cursor =
        editor->textCursor();

    if (!cursor.hasSelection())
    {
        editor->mergeCurrentCharFormat(
            format
        );
    }
    else
    {
        cursor.mergeCharFormat(
            format
        );

        editor->setTextCursor(
            cursor
        );
    }

    emit formattingChanged();

    updateToolbarFromSelection();
}

// ============================================================
// TOOLBAR UPDATE
// ============================================================

void TextEditor::updateToolbarFromSelection()
{
    if (!editor)
        return;

    updatingToolbar = true;

    QTextCharFormat format =
        editor->currentCharFormat();

    const QFont font =
        format.font();

    fontCombo->setCurrentText(
        font.family()
    );

    int size =
        qRound(
            font.pointSizeF()
        );

    if (size > 0)
    {
        fontSize->setValue(size);
    }

    boldButton->setChecked(
        font.bold()
    );

    italicButton->setChecked(
        font.italic()
    );

    underlineButton->setChecked(
        font.underline()
    );

    strikeButton->setChecked(
        font.strikeOut()
    );

    const auto alignment =
        editor->textCursor()
            .blockFormat()
            .alignment();

    leftButton->setChecked(
        alignment & Qt::AlignLeft
    );

    centerButton->setChecked(
        alignment & Qt::AlignHCenter
    );

    rightButton->setChecked(
        alignment & Qt::AlignRight
    );

    updatingToolbar = false;
}

// ============================================================
// TEXT COLOR
// ============================================================

void TextEditor::chooseTextColor()
{
    if (!editor)
        return;

    QColor color =
        QColorDialog::getColor(
            Qt::white,
            this,
            "Text Color"
        );

    if (!color.isValid())
        return;

    QTextCharFormat format;

    format.setForeground(
        color
    );

    applyFormat(format);
}

// ============================================================
// HIGHLIGHT
// ============================================================

void TextEditor::chooseHighlightColor()
{
    if (!editor)
        return;

    QColor color =
        QColorDialog::getColor(
            Qt::yellow,
            this,
            "Highlight Color"
        );

    if (!color.isValid())
        return;

    QTextCharFormat format;

    format.setBackground(
        color
    );

    applyFormat(format);
}

// ============================================================
// CLEAR FORMATTING
// ============================================================

void TextEditor::clearFormatting()
{
    if (!editor)
        return;

    QTextCursor cursor =
        editor->textCursor();

    QTextCharFormat format;

    format.setFontWeight(
        QFont::Normal
    );

    format.setFontItalic(false);
    format.setFontUnderline(false);
    format.setFontStrikeOut(false);

    format.setForeground(
        QBrush(Qt::black)
    );

    format.setBackground(
        QBrush(Qt::NoBrush)
    );

    format.setVerticalAlignment(
        QTextCharFormat::AlignNormal
    );

    if (cursor.hasSelection())
    {
        cursor.mergeCharFormat(
            format
        );

        editor->setTextCursor(
            cursor
        );
    }
    else
    {
        editor->setCurrentCharFormat(
            format
        );
    }

    emit formattingChanged();

    updateToolbarFromSelection();
}

// ============================================================
// COPY FORMAT
// ============================================================

void TextEditor::copyFormatting()
{
    if (!editor)
        return;

    QTextCursor cursor =
        editor->textCursor();

    if (!cursor.hasSelection())
        return;

    copiedFormat =
        cursor.charFormat();

    hasCopiedFormat = true;

    formatPainterButton->setText(
        "Paste Format"
    );
}

// ============================================================
// PASTE FORMAT
// ============================================================

void TextEditor::pasteFormatting()
{
    if (!editor ||
        !hasCopiedFormat)
    {
        return;
    }

    applyFormat(
        copiedFormat
    );

    formatPainterButton->setText(
        "Format Painter"
    );
}

// ============================================================
// ALIGNMENT
// ============================================================

void TextEditor::setAlignment(
    Qt::Alignment alignment
)
{
    if (!editor)
        return;

    QTextCursor cursor =
        editor->textCursor();

    QTextBlockFormat blockFormat =
        cursor.blockFormat();

    blockFormat.setAlignment(
        alignment
    );

    cursor.setBlockFormat(
        blockFormat
    );

    editor->setTextCursor(
        cursor
    );

    emit formattingChanged();

    updateToolbarFromSelection();
}

// ============================================================
// HEADING
// ============================================================

void TextEditor::setHeading(
    const QString &style
)
{
    if (!editor)
        return;

    QTextCursor cursor =
        editor->textCursor();

    QTextBlockFormat blockFormat =
        cursor.blockFormat();

    Q_UNUSED(blockFormat);

    QTextCharFormat charFormat;

    if (style == "Title")
    {
        charFormat.setFontPointSize(24);
        charFormat.setFontWeight(
            QFont::Bold
        );
    }
    else if (style == "Heading 1")
    {
        charFormat.setFontPointSize(20);
        charFormat.setFontWeight(
            QFont::Bold
        );
    }
    else if (style == "Heading 2")
    {
        charFormat.setFontPointSize(16);
        charFormat.setFontWeight(
            QFont::Bold
        );
    }
    else if (style == "Page Title")
    {
        charFormat.setFontPointSize(28);
        charFormat.setFontWeight(
            QFont::Bold
        );
    }
    else
    {
        charFormat.setFontPointSize(14);
        charFormat.setFontWeight(
            QFont::Normal
        );
    }

    cursor.mergeCharFormat(
        charFormat
    );

    editor->setTextCursor(
        cursor
    );

    emit formattingChanged();

    updateToolbarFromSelection();
}

// ============================================================
// BULLET LIST
// ============================================================

void TextEditor::insertBulletList()
{
    if (!editor)
        return;

    QTextCursor cursor =
        editor->textCursor();

    cursor.createList(
        QTextListFormat::ListDisc
    );

    editor->setTextCursor(
        cursor
    );
}

// ============================================================
// NUMBERED LIST
// ============================================================

void TextEditor::insertNumberedList()
{
    if (!editor)
        return;

    QTextCursor cursor =
        editor->textCursor();

    cursor.createList(
        QTextListFormat::ListDecimal
    );

    editor->setTextCursor(
        cursor
    );
}