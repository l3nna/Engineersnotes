#include "MainWindow.h"
#include "Canvas/BlueprintCanvas.h"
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
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QButtonGroup>
#include <QFileInfo>

// ============================================================
// Constructor
// ============================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("EngineerNotebook");

    resize(1400, 900);

    setupUI();
}

// ============================================================
// Setup UI
// ============================================================

void MainWindow::setupUI()
{
    // --------------------------------------------------------
    // Central Widget
    // --------------------------------------------------------

    QWidget *centralWidget = new QWidget(this);

    setCentralWidget(centralWidget);

    // --------------------------------------------------------
    // Main Layout
    // --------------------------------------------------------

    QVBoxLayout *mainLayout =
        new QVBoxLayout(centralWidget);

    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ========================================================
    // TOP BAR
    // ========================================================

    QFrame *topBar =
        new QFrame(centralWidget);

    topBar->setFixedHeight(60);

    topBar->setObjectName("topBar");

    QHBoxLayout *topLayout =
        new QHBoxLayout(topBar);

    topLayout->setContentsMargins(
        20,
        0,
        20,
        0
    );

    topLayout->setSpacing(10);

    // --------------------------------------------------------
    // Application Title
    // --------------------------------------------------------

    QLabel *title =
        new QLabel("ENGINEER NOTEBOOK");

    title->setObjectName("appTitle");

    topLayout->addWidget(title);

    topLayout->addStretch();

    // --------------------------------------------------------
    // Tool Buttons
    // --------------------------------------------------------

    QPushButton *selectButton =
        new QPushButton("SELECT");

    QPushButton *drawButton =
        new QPushButton("DRAW");

    QPushButton *lineButton =
        new QPushButton("LINE");

    selectButton->setCheckable(true);
    drawButton->setCheckable(true);
    lineButton->setCheckable(true);

    selectButton->setObjectName("toolButton");
    drawButton->setObjectName("toolButton");
    lineButton->setObjectName("toolButton");

    // --------------------------------------------------------
    // Button Group
    // --------------------------------------------------------

    QButtonGroup *toolGroup =
        new QButtonGroup(this);

    toolGroup->setExclusive(true);

    toolGroup->addButton(selectButton);
    toolGroup->addButton(drawButton);
    toolGroup->addButton(lineButton);

    // SELECT is default
    selectButton->setChecked(true);

    topLayout->addWidget(selectButton);
    topLayout->addWidget(drawButton);
    topLayout->addWidget(lineButton);

    mainLayout->addWidget(topBar);

    // ========================================================
    // CONTENT AREA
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

    mainLayout->addLayout(contentLayout);

    // ========================================================
    // LEFT SIDEBAR
    // ========================================================

    QFrame *sidebar =
        new QFrame(centralWidget);

    sidebar->setFixedWidth(220);

    sidebar->setObjectName("sidebar");

    QVBoxLayout *sidebarLayout =
        new QVBoxLayout(sidebar);

    sidebarLayout->setContentsMargins(
        15,
        20,
        15,
        20
    );

    sidebarLayout->setSpacing(10);

    // --------------------------------------------------------
    // Project Label
    // --------------------------------------------------------

    QLabel *projectLabel =
        new QLabel("PROJECT");

    projectLabel->setObjectName(
        "sectionLabel"
    );

    sidebarLayout->addWidget(
        projectLabel
    );

    // --------------------------------------------------------
    // Project Buttons
    // --------------------------------------------------------

    QPushButton *newProjectButton =
        new QPushButton("+  New Project");

    QPushButton *openProjectButton =
        new QPushButton("   Open Project");

    QPushButton *saveProjectButton =
        new QPushButton("   Save Project");

    newProjectButton->setObjectName(
        "sidebarButton"
    );

    openProjectButton->setObjectName(
        "sidebarButton"
    );

    saveProjectButton->setObjectName(
        "sidebarButton"
    );

    sidebarLayout->addWidget(
        newProjectButton
    );

    sidebarLayout->addWidget(
        openProjectButton
    );

    sidebarLayout->addWidget(
        saveProjectButton
    );

    // --------------------------------------------------------
    // Separator
    // --------------------------------------------------------

    QFrame *separator =
        new QFrame();

    separator->setFrameShape(
        QFrame::HLine
    );

    separator->setObjectName(
        "separator"
    );

    sidebarLayout->addWidget(
        separator
    );

    // --------------------------------------------------------
    // Tools
    // --------------------------------------------------------

    QLabel *toolsLabel =
        new QLabel("TOOLS");

    toolsLabel->setObjectName(
        "sectionLabel"
    );

    sidebarLayout->addWidget(
        toolsLabel
    );

    QPushButton *selectToolButton =
        new QPushButton("Select");

    QPushButton *drawToolButton =
        new QPushButton("Free Draw");

    QPushButton *lineToolButton =
        new QPushButton("Line");

    selectToolButton->setObjectName(
        "sidebarButton"
    );

    drawToolButton->setObjectName(
        "sidebarButton"
    );

    lineToolButton->setObjectName(
        "sidebarButton"
    );

    sidebarLayout->addWidget(
        selectToolButton
    );

    sidebarLayout->addWidget(
        drawToolButton
    );

    sidebarLayout->addWidget(
        lineToolButton
    );

    sidebarLayout->addStretch();

    // --------------------------------------------------------
    // Status
    // --------------------------------------------------------

    QLabel *statusLabel =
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
    // BLUEPRINT CANVAS
    // ========================================================

    BlueprintCanvas *canvas =
        new BlueprintCanvas(centralWidget);

    canvas->setObjectName(
        "blueprintCanvas"
    );

    contentLayout->addWidget(
        canvas,
        1
    );

    // ========================================================
    // TOOL CONNECTIONS
    // ========================================================

    // --------------------------------------------------------
    // Top SELECT button
    // --------------------------------------------------------

    connect(
        selectButton,
        &QPushButton::clicked,
        this,
        [canvas]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Select
            );
        }
    );

    // --------------------------------------------------------
    // Top DRAW button
    // --------------------------------------------------------

    connect(
        drawButton,
        &QPushButton::clicked,
        this,
        [canvas]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Draw
            );
        }
    );

    // --------------------------------------------------------
    // Top LINE button
    // --------------------------------------------------------

    connect(
        lineButton,
        &QPushButton::clicked,
        this,
        [canvas]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Line
            );
        }
    );

    // ========================================================
    // SIDEBAR TOOL CONNECTIONS
    // ========================================================

    connect(
        selectToolButton,
        &QPushButton::clicked,
        this,
        [canvas, selectButton]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Select
            );

            selectButton->setChecked(true);
        }
    );

    connect(
        drawToolButton,
        &QPushButton::clicked,
        this,
        [canvas, drawButton]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Draw
            );

            drawButton->setChecked(true);
        }
    );

    connect(
        lineToolButton,
        &QPushButton::clicked,
        this,
        [canvas, lineButton]()
        {
            canvas->setTool(
                BlueprintCanvas::Tool::Line
            );

            lineButton->setChecked(true);
        }
    );

    // ========================================================
    // PROJECT BUTTONS
    // ========================================================

    connect(
    newProjectButton,
    &QPushButton::clicked,
    this,
    [canvas, this]()
    {
        QMessageBox::StandardButton reply;

        reply = QMessageBox::question(
            this,
            "New Project",
            "Create a new project?\n"
            "All unsaved changes will be lost.",
            QMessageBox::Yes | QMessageBox::No
        );

        if (reply == QMessageBox::Yes)
        {
            canvas->clearCanvas();

            setWindowTitle(
                "EngineerNotebook - Untitled"
            );
        }
    }
);

    connect(
    openProjectButton,
    &QPushButton::clicked,
    this,
    [canvas, this]()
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

        QByteArray data =
            file.readAll();

        file.close();

        QJsonParseError error;

        QJsonDocument document =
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
                "Invalid project format."
            );

            return;
        }

        QJsonObject projectObject =
            document.object();

        QJsonObject canvasObject =
            projectObject["canvas"]
                .toObject();

        if (!canvas->loadFromJson(
                canvasObject))
        {
            QMessageBox::critical(
                this,
                "Open Error",
                "Could not load canvas data."
            );

            return;
        }

        setWindowTitle(
            "EngineerNotebook - " +
            QFileInfo(fileName).fileName()
        );
    }
);

    connect(
    saveProjectButton,
    &QPushButton::clicked,
    this,
    [canvas, this]()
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

        if (!fileName.endsWith(".enp"))
        {
            fileName += ".enp";
        }

        QJsonObject projectObject;

        projectObject["application"] =
            "EngineerNotebook";

        projectObject["version"] =
            "0.1";

        QJsonObject canvasObject;

        canvas->saveToJson(
            canvasObject
        );

        projectObject["canvas"] =
            canvasObject;

        QJsonDocument document(
            projectObject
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
    }
);

    // ========================================================
    // INITIAL TOOL
    // ========================================================

    canvas->setTool(
        BlueprintCanvas::Tool::Select
    );

    // ========================================================
    // STYLESHEET
    // ========================================================

    setStyleSheet(R"(
        QMainWindow {
            background-color: #071A2B;
        }

        QWidget {
            font-family: "Segoe UI";
            font-size: 13px;
            color: #C8E8F5;
        }

        #topBar {
            background-color: #0B2235;
            border-bottom: 1px solid #1A4357;
        }

        #appTitle {
            font-size: 17px;
            font-weight: bold;
            letter-spacing: 2px;
            color: #7FDBFF;
        }

        #sidebar {
            background-color: #091E30;
            border-right: 1px solid #1A4357;
        }

        #sectionLabel {
            color: #4E8299;
            font-size: 11px;
            font-weight: bold;
            letter-spacing: 1px;
            padding-top: 8px;
            padding-bottom: 3px;
        }

        #toolButton {
            background-color: #102D42;
            border: 1px solid #24546B;
            border-radius: 4px;
            padding: 8px 14px;
            color: #9BDDF3;
        }

        #toolButton:hover {
            background-color: #163B52;
            border-color: #3D7894;
        }

        #toolButton:checked {
            background-color: #164C68;
            border-color: #54C7F5;
            color: #FFFFFF;
        }

        #sidebarButton {
            background-color: transparent;
            border: 1px solid transparent;
            border-radius: 4px;
            text-align: left;
            padding: 9px 10px;
            color: #9BBECD;
        }

        #sidebarButton:hover {
            background-color: #102D42;
            border-color: #1D465B;
            color: #FFFFFF;
        }

        #separator {
            background-color: #1A4357;
            max-height: 1px;
            margin-top: 10px;
            margin-bottom: 10px;
        }

        #statusLabel {
            color: #3E748A;
            font-size: 10px;
            letter-spacing: 1px;
        }

        #blueprintCanvas {
            background-color: #071A2B;
        }
    )");
}