#include "MainWindow.h"

#include "Canvas/BlueprintCanvas.h"
#include "Canvas/TextEditor.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QFile>

#include <QJsonDocument>
#include <QJsonObject>

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>

#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QButtonGroup>

#include <QFileInfo>
#include <QTextEdit>

// ============================================================
// CONSTRUCTOR
// ============================================================

MainWindow::MainWindow(
    QWidget *parent
)
    : QMainWindow(parent)
{
    setWindowTitle(
        "EngineerNotebook"
    );

    resize(
        1500,
        900
    );

    setupUI();
    setupConnections();
    applyApplicationStyle();

    canvas->setTool(
        BlueprintCanvas::Tool::Select
    );

    statusLabel->setText(
        "READY"
    );
}

// ============================================================
// UI
// ============================================================

void MainWindow::setupUI()
{
    QWidget *centralWidget =
        new QWidget(this);

    setCentralWidget(
        centralWidget
    );

    QVBoxLayout *mainLayout =
        new QVBoxLayout(
            centralWidget
        );

    mainLayout->setContentsMargins(
        0,
        0,
        0,
        0
    );

    mainLayout->setSpacing(0);

    // ========================================================
    // TOP BAR
    // ========================================================

    QFrame *topBar =
        new QFrame(
            centralWidget
        );

    topBar->setFixedHeight(68);

    topBar->setObjectName(
        "topBar"
    );

    QHBoxLayout *topLayout =
        new QHBoxLayout(
            topBar
        );

    topLayout->setContentsMargins(
        24,
        0,
        24,
        0
    );

    topLayout->setSpacing(8);

    QLabel *title =
        new QLabel(
            "ENGINEER NOTEBOOK"
        );

    title->setObjectName(
        "appTitle"
    );

    QLabel *subtitle =
        new QLabel(
            "ENGINEERING WORKSPACE"
        );

    subtitle->setObjectName(
        "appSubtitle"
    );

    topLayout->addWidget(
        title
    );

    topLayout->addSpacing(12);

    topLayout->addWidget(
        subtitle
    );

    topLayout->addStretch();

    QPushButton *selectButton =
        new QPushButton("SELECT");

    QPushButton *drawButton =
        new QPushButton("DRAW");

    QPushButton *lineButton =
        new QPushButton("LINE");

    QPushButton *textButton =
        new QPushButton("TEXT");

    QList<QPushButton *> topButtons =
    {
        selectButton,
        drawButton,
        lineButton,
        textButton
    };

    for (QPushButton *button : topButtons)
    {
        button->setCheckable(true);

        button->setMinimumSize(
            82,
            36
        );

        button->setObjectName(
            "toolButton"
        );

        topLayout->addWidget(
            button
        );
    }

    QButtonGroup *toolGroup =
        new QButtonGroup(this);

    toolGroup->setExclusive(true);

    for (QPushButton *button : topButtons)
    {
        toolGroup->addButton(
            button
        );
    }

    selectButton->setChecked(true);

    mainLayout->addWidget(
        topBar
    );

    // ========================================================
    // CONTENT
    // ========================================================

    QHBoxLayout *contentLayout =
        new QHBoxLayout();

    contentLayout->setContentsMargins(
        0,
        0,
        0,
        0
    );

    contentLayout->setSpacing(0);

    mainLayout->addLayout(
        contentLayout
    );

    // ========================================================
    // SIDEBAR
    // ========================================================

    QFrame *sidebar =
        new QFrame(
            centralWidget
        );

    sidebar->setFixedWidth(230);

    sidebar->setObjectName(
        "sidebar"
    );

    QVBoxLayout *sidebarLayout =
        new QVBoxLayout(
            sidebar
        );

    sidebarLayout->setContentsMargins(
        16,
        22,
        16,
        18
    );

    sidebarLayout->setSpacing(6);

    QLabel *projectLabel =
        new QLabel("PROJECT");

    projectLabel->setObjectName(
        "sectionLabel"
    );

    sidebarLayout->addWidget(
        projectLabel
    );

    QPushButton *newProjectButton =
        new QPushButton(
            "+ New Project"
        );

    QPushButton *openProjectButton =
        new QPushButton(
            " Open Project"
        );

    QPushButton *saveProjectButton =
        new QPushButton(
            " Save Project"
        );

    QList<QPushButton *> projectButtons =
    {
        newProjectButton,
        openProjectButton,
        saveProjectButton
    };

    for (QPushButton *button : projectButtons)
    {
        button->setObjectName(
            "sidebarButton"
        );

        sidebarLayout->addWidget(
            button
        );
    }

    QFrame *separator =
        new QFrame();

    separator->setFrameShape(
        QFrame::HLine
    );

    separator->setObjectName(
        "separator"
    );

    sidebarLayout->addSpacing(12);

    sidebarLayout->addWidget(
        separator
    );

    sidebarLayout->addSpacing(12);

    QLabel *toolsLabel =
        new QLabel("TOOLS");

    toolsLabel->setObjectName(
        "sectionLabel"
    );

    sidebarLayout->addWidget(
        toolsLabel
    );

    QPushButton *selectToolButton =
        new QPushButton(
            "Select"
        );

    QPushButton *drawToolButton =
        new QPushButton(
            "Free Draw"
        );

    QPushButton *lineToolButton =
        new QPushButton(
            "Line"
        );

    QPushButton *textToolButton =
        new QPushButton(
            "Text"
        );

    QList<QPushButton *> sidebarToolButtons =
    {
        selectToolButton,
        drawToolButton,
        lineToolButton,
        textToolButton
    };

    for (QPushButton *button :
         sidebarToolButtons)
    {
        button->setObjectName(
            "sidebarButton"
        );

        sidebarLayout->addWidget(
            button
        );
    }

    sidebarLayout->addStretch();

    statusLabel =
        new QLabel("READY");

    statusLabel->setObjectName(
        "statusLabel"
    );

    sidebarLayout->addWidget(
        statusLabel
    );

    contentLayout->addWidget(
        sidebar
    );

    // ========================================================
    // CANVAS
    // ========================================================

    canvas =
        new BlueprintCanvas(
            centralWidget
        );

    canvas->setObjectName(
        "blueprintCanvas"
    );

    contentLayout->addWidget(
        canvas,
        1
    );

    // ========================================================
    // TEXT EDITOR
    // ========================================================

    textEditor =
        new TextEditor(
            centralWidget
        );

    textEditor->setObjectName(
        "textEditor"
    );

    textEditor->setFixedWidth(
        340
    );

    contentLayout->addWidget(
        textEditor
    );

    // ========================================================
    // PROJECT - NEW
    // ========================================================

    connect(
        newProjectButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            QMessageBox::StandardButton reply =
                QMessageBox::question(
                    this,
                    "New Project",
                    "Create a new project?\n"
                    "All unsaved changes will be lost.",
                    QMessageBox::Yes |
                    QMessageBox::No
                );

            if (reply != QMessageBox::Yes)
                return;

            canvas->clearCanvas();

            textEditor->setEditor(
                nullptr
            );

            setWindowTitle(
                "EngineerNotebook - Untitled"
            );

            statusLabel->setText(
                "NEW PROJECT"
            );
        }
    );

    // ========================================================
    // PROJECT - OPEN
    // ========================================================

    connect(
        openProjectButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            QString fileName =
                QFileDialog::getOpenFileName(
                    this,
                    "Open EngineerNotebook Project",
                    "",
                    "EngineerNotebook Project (*.enp)"
                );

            if (fileName.isEmpty())
                return;

            QFile file(fileName);

            if (!file.open(
                    QIODevice::ReadOnly))
            {
                QMessageBox::critical(
                    this,
                    "Open Error",
                    "Could not open the project."
                );

                return;
            }

            const QByteArray data =
                file.readAll();

            file.close();

            QJsonParseError error;

            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data,
                    &error
                );

            if (error.error !=
                QJsonParseError::NoError)
            {
                QMessageBox::critical(
                    this,
                    "Open Error",
                    "The project file is invalid."
                );

                return;
            }

            if (!document.isObject())
            {
                QMessageBox::critical(
                    this,
                    "Open Error",
                    "The project does not contain a valid JSON object."
                );

                return;
            }

            const QJsonObject project =
                document.object();

            if (!project.contains("canvas"))
            {
                QMessageBox::critical(
                    this,
                    "Open Error",
                    "The project does not contain canvas data."
                );

                return;
            }

            canvas->loadFromJson(
                project["canvas"].toObject()
            );

            textEditor->setEditor(
                nullptr
            );

            setWindowTitle(
                "EngineerNotebook - " +
                QFileInfo(fileName).fileName()
            );

            statusLabel->setText(
                "PROJECT LOADED"
            );
        }
    );

    // ========================================================
    // PROJECT - SAVE
    // ========================================================

    connect(
        saveProjectButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            QString fileName =
                QFileDialog::getSaveFileName(
                    this,
                    "Save EngineerNotebook Project",
                    "",
                    "EngineerNotebook Project (*.enp)"
                );

            if (fileName.isEmpty())
                return;

            if (!fileName.endsWith(
                    ".enp",
                    Qt::CaseInsensitive))
            {
                fileName += ".enp";
            }

            QJsonObject project;

            project["application"] =
                "EngineerNotebook";

            project["version"] =
                "0.5";

            QJsonObject canvasObject;

            canvas->saveToJson(
                canvasObject
            );

            project["canvas"] =
                canvasObject;

            const QJsonDocument document(
                project
            );

            QFile file(fileName);

            if (!file.open(
                    QIODevice::WriteOnly))
            {
                QMessageBox::critical(
                    this,
                    "Save Error",
                    "Could not save the project."
                );

                return;
            }

            file.write(
                document.toJson(
                    QJsonDocument::Indented
                )
            );

            file.close();

            setWindowTitle(
                "EngineerNotebook - " +
                QFileInfo(fileName).fileName()
            );

            statusLabel->setText(
                "PROJECT SAVED"
            );
        }
    );

    // ========================================================
    // TOOL ACTIVATION
    // ========================================================

    auto activateTool =
        [this](
            BlueprintCanvas::Tool tool,
            const QString &status
        )
        {
            canvas->setTool(tool);

            statusLabel->setText(
                status
            );
        };

    connect(
        selectButton,
        &QPushButton::clicked,
        this,
        [activateTool]()
        {
            activateTool(
                BlueprintCanvas::Tool::Select,
                "SELECT"
            );
        }
    );

    connect(
        drawButton,
        &QPushButton::clicked,
        this,
        [activateTool]()
        {
            activateTool(
                BlueprintCanvas::Tool::Draw,
                "DRAW"
            );
        }
    );

    connect(
        lineButton,
        &QPushButton::clicked,
        this,
        [activateTool]()
        {
            activateTool(
                BlueprintCanvas::Tool::Line,
                "LINE"
            );
        }
    );

    connect(
        textButton,
        &QPushButton::clicked,
        this,
        [activateTool]()
        {
            activateTool(
                BlueprintCanvas::Tool::Text,
                "CLICK CANVAS TO CREATE TEXT"
            );
        }
    );

    // ========================================================
    // SIDEBAR TOOLS
    // ========================================================

    connect(
        selectToolButton,
        &QPushButton::clicked,
        this,
        [this, selectButton]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Select
            );

            selectButton->setChecked(
                true
            );

            statusLabel->setText(
                "SELECT"
            );
        }
    );

    connect(
        drawToolButton,
        &QPushButton::clicked,
        this,
        [this, drawButton]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Draw
            );

            drawButton->setChecked(
                true
            );

            statusLabel->setText(
                "DRAW"
            );
        }
    );

    connect(
        lineToolButton,
        &QPushButton::clicked,
        this,
        [this, lineButton]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Line
            );

            lineButton->setChecked(
                true
            );

            statusLabel->setText(
                "LINE"
            );
        }
    );

    connect(
        textToolButton,
        &QPushButton::clicked,
        this,
        [this, textButton]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Text
            );

            textButton->setChecked(
                true
            );

            statusLabel->setText(
                "CLICK CANVAS TO CREATE TEXT"
            );
        }
    );
}

// ============================================================
// CONNECTIONS
// ============================================================

void MainWindow::setupConnections()
{
    connect(
        canvas,
        &BlueprintCanvas::editorChanged,
        this,
        [this](QTextEdit *editor)
        {
            textEditor->setEditor(
                editor
            );
        }
    );

    connect(
        canvas,
        &BlueprintCanvas::textSelected,
        this,
        [this](const QString &)
        {
            statusLabel->setText(
                "TEXT SELECTED"
            );
        }
    );
}

// ============================================================
// STYLE
// ============================================================

void MainWindow::applyApplicationStyle()
{
    setStyleSheet(R"(

        /* =====================================================
           GLOBAL
           ===================================================== */

        QMainWindow {
            background: #06131D;
        }

        QWidget {
            font-family: "Segoe UI";
            font-size: 13px;
            color: #C9E6F2;
        }

        /* =====================================================
           TOP BAR
           ===================================================== */

        #topBar {
            background: #091C29;
            border-bottom: 1px solid #193D4D;
        }

        #appTitle {
            color: #9AE7FF;
            font-size: 18px;
            font-weight: 700;
        }

        #appSubtitle {
            color: #4B7789;
            font-size: 10px;
        }

        /* =====================================================
           TOP TOOLS
           ===================================================== */

        #toolButton {
            background: #0C2534;
            border: 1px solid #23495A;
            border-radius: 6px;
            padding: 7px 15px;
            color: #8DBDCC;
            font-size: 10px;
            font-weight: 700;
        }

        #toolButton:hover {
            background: #123548;
            border-color: #3E7D92;
            color: #DDF7FF;
        }

        #toolButton:checked {
            background: #12516A;
            border-color: #70DBFF;
            color: #FFFFFF;
        }

        /* =====================================================
           SIDEBAR
           ===================================================== */

        #sidebar {
            background: #081A26;
            border-right: 1px solid #193D4D;
        }

        #sectionLabel {
            color: #4C8397;
            font-size: 10px;
            font-weight: 700;
            padding-bottom: 4px;
        }

        #sidebarButton {
            background: transparent;
            border: 1px solid transparent;
            border-radius: 6px;
            text-align: left;
            padding: 10px 12px;
            color: #87AEBE;
        }

        #sidebarButton:hover {
            background: #0D2A3B;
            border-color: #20495B;
            color: #DDF6FF;
        }

        #separator {
            background: #193D4D;
            max-height: 1px;
        }

        #statusLabel {
            color: #46768A;
            font-size: 9px;
            font-weight: 700;
            padding-top: 10px;
        }

        /* =====================================================
           TEXT EDITOR
           ===================================================== */

        #textEditor {
            background: #081A26;
            border-left: 1px solid #193D4D;
        }

        #textEditorTitle {
            color: #84DEFF;
            font-size: 11px;
            font-weight: 700;
            padding-bottom: 4px;
        }

        #textEditorHint {
            color: #527789;
            font-size: 10px;
        }

        #editorSection {
            color: #426F81;
            font-size: 9px;
            font-weight: 700;
            padding-top: 6px;
        }

        /* =====================================================
           EDITOR CONTROLS
           ===================================================== */

        QComboBox,
        QSpinBox,
        QToolButton {
            background: #0D2737;
            border: 1px solid #234B5D;
            border-radius: 5px;
            padding: 6px;
            color: #C9E6F2;
        }

        QComboBox:hover,
        QSpinBox:hover,
        QToolButton:hover {
            background: #123449;
            border-color: #4BB6D5;
        }

        QToolButton:checked {
            background: #15546D;
            border-color: #68D8FA;
            color: white;
        }

        QComboBox QAbstractItemView {
            background: #0D2737;
            color: #C9E6F2;
            border: 1px solid #234B5D;
            selection-background-color: #15546D;
            selection-color: white;
        }

        QSpinBox {
            min-width: 68px;
        }

        /* =====================================================
           SCROLLBARS
           ===================================================== */

        QScrollBar:vertical {
            background: #071822;
            width: 9px;
            margin: 0;
        }

        QScrollBar::handle:vertical {
            background: #20485A;
            border-radius: 4px;
            min-height: 30px;
        }

        QScrollBar::handle:vertical:hover {
            background: #34748B;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0px;
        }

    )");
}