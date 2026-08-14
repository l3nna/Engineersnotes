#include "MainWindow.h"
#include "Canvas/BlueprintCanvas.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QToolBar>
#include <QVBoxLayout>
#include <QStatusBar>
#include <QSizePolicy>
#include <QAction>

// ============================================================
// Constructor
// ============================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("EngineerNotebook");
    resize(1400, 900);

    setupMenuBar();
    setupUI();
    setupStatusBar();
    setupStyle();
}

// ============================================================
// Menu Bar
// ============================================================

void MainWindow::setupMenuBar()
{
    QMenu *fileMenu = menuBar()->addMenu("File");
    QMenu *editMenu = menuBar()->addMenu("Edit");
    QMenu *viewMenu = menuBar()->addMenu("View");
    QMenu *insertMenu = menuBar()->addMenu("Insert");
    QMenu *toolsMenu = menuBar()->addMenu("Tools");

    // File
    fileMenu->addAction("New Project");
    fileMenu->addAction("Open Project");
    fileMenu->addAction("Save Project");

    fileMenu->addSeparator();

    fileMenu->addAction("Exit", this, &QWidget::close);

    // Edit
    editMenu->addAction("Undo");
    editMenu->addAction("Redo");

    editMenu->addSeparator();

    editMenu->addAction("Cut");
    editMenu->addAction("Copy");
    editMenu->addAction("Paste");

    // View
    viewMenu->addAction("Zoom In");
    viewMenu->addAction("Zoom Out");
    viewMenu->addAction("Reset Zoom");

    // Insert
    insertMenu->addAction("Text");
    insertMenu->addAction("Line");
    insertMenu->addAction("Rectangle");
    insertMenu->addAction("Circle");
    insertMenu->addAction("Image");

    // Tools
    toolsMenu->addAction("Settings");
}

// ============================================================
// Main UI
// ============================================================

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ========================================================
    // LEFT SIDEBAR
    // ========================================================

    QFrame *sidebar = new QFrame();

    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(260);

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);

    sidebarLayout->setContentsMargins(18, 20, 18, 20);
    sidebarLayout->setSpacing(8);

    // Application title

    QLabel *appTitle = new QLabel("ENGINEER");
    appTitle->setObjectName("appTitle");

    QLabel *appSubtitle = new QLabel("NOTEBOOK");
    appSubtitle->setObjectName("appSubtitle");

    sidebarLayout->addWidget(appTitle);
    sidebarLayout->addWidget(appSubtitle);

    sidebarLayout->addSpacing(25);

    // Workspace

    QLabel *workspaceLabel = new QLabel("WORKSPACE");
    workspaceLabel->setObjectName("sectionLabel");

    sidebarLayout->addWidget(workspaceLabel);

    QPushButton *newProjectButton =
        new QPushButton("+   New Project");

    newProjectButton->setObjectName("newProjectButton");

    sidebarLayout->addWidget(newProjectButton);

    sidebarLayout->addSpacing(18);

    // Projects

    QLabel *projectsLabel = new QLabel("PROJECTS");
    projectsLabel->setObjectName("sectionLabel");

    sidebarLayout->addWidget(projectsLabel);

    QPushButton *robotButton =
        new QPushButton("▸   Robot");

    QPushButton *electronicsButton =
        new QPushButton("▸   Electronics");

    QPushButton *physicsButton =
        new QPushButton("▸   Physics");

    robotButton->setObjectName("projectButton");
    electronicsButton->setObjectName("projectButton");
    physicsButton->setObjectName("projectButton");

    sidebarLayout->addWidget(robotButton);
    sidebarLayout->addWidget(electronicsButton);
    sidebarLayout->addWidget(physicsButton);

    sidebarLayout->addSpacing(18);

    // Pages

    QLabel *pagesLabel = new QLabel("PAGES");
    pagesLabel->setObjectName("sectionLabel");

    sidebarLayout->addWidget(pagesLabel);

    QPushButton *overviewButton =
        new QPushButton("   Overview");

    QPushButton *circuitButton =
        new QPushButton("   Circuit");

    QPushButton *notesButton =
        new QPushButton("   Notes");

    overviewButton->setObjectName("pageButton");
    circuitButton->setObjectName("pageButton");
    notesButton->setObjectName("pageButton");

    sidebarLayout->addWidget(overviewButton);
    sidebarLayout->addWidget(circuitButton);
    sidebarLayout->addWidget(notesButton);

    sidebarLayout->addStretch();

    // Version

    QLabel *versionLabel =
        new QLabel("ENGINEERNOTEBOOK  •  v0.1");

    versionLabel->setObjectName("versionLabel");

    sidebarLayout->addWidget(versionLabel);

    // ========================================================
    // MAIN CANVAS AREA
    // ========================================================

    QFrame *mainArea = new QFrame();

    mainArea->setObjectName("mainArea");

    QVBoxLayout *mainAreaLayout = new QVBoxLayout(mainArea);

    mainAreaLayout->setContentsMargins(0, 0, 0, 0);
    mainAreaLayout->setSpacing(0);

    // ========================================================
    // TOOLBAR
    // ========================================================

    QFrame *toolbar = new QFrame();

    toolbar->setObjectName("toolbar");
    toolbar->setFixedHeight(52);

    QHBoxLayout *toolbarLayout = new QHBoxLayout(toolbar);

    toolbarLayout->setContentsMargins(16, 8, 16, 8);
    toolbarLayout->setSpacing(6);

    QPushButton *selectButton =
        new QPushButton("Select");

    QPushButton *drawButton =
        new QPushButton("Draw");

    QPushButton *lineButton =
        new QPushButton("Line");

    QPushButton *textButton =
        new QPushButton("Text");

    QPushButton *shapeButton =
        new QPushButton("Shape");

    selectButton->setObjectName("toolButton");
    drawButton->setObjectName("toolButton");
    lineButton->setObjectName("toolButton");
    textButton->setObjectName("toolButton");
    shapeButton->setObjectName("toolButton");

    toolbarLayout->addWidget(selectButton);
    toolbarLayout->addWidget(drawButton);
    toolbarLayout->addWidget(lineButton);
    toolbarLayout->addWidget(textButton);
    toolbarLayout->addWidget(shapeButton);

    toolbarLayout->addStretch();

    QLabel *documentName =
        new QLabel("Untitled Project");

    documentName->setObjectName("documentName");

    toolbarLayout->addWidget(documentName);

    mainAreaLayout->addWidget(toolbar);

    // ========================================================
    // BLUEPRINT CANVAS
    // ========================================================

    BlueprintCanvas *canvas =
        new BlueprintCanvas();

    canvas->setObjectName("blueprintCanvas");

    mainAreaLayout->addWidget(canvas);

    // ========================================================
    // ADD TO MAIN WINDOW
    // ========================================================

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(mainArea);
}

// ============================================================
// Status Bar
// ============================================================

void MainWindow::setupStatusBar()
{
    QLabel *coordinates =
        new QLabel("X: 0.00    Y: 0.00");

    coordinates->setObjectName("statusText");

    QLabel *grid =
        new QLabel("GRID: 10 mm");

    grid->setObjectName("statusText");

    QLabel *zoom =
        new QLabel("ZOOM: 100%");

    zoom->setObjectName("statusText");

    QLabel *status =
        new QLabel("●  READY");

    status->setObjectName("readyStatus");

    statusBar()->addWidget(coordinates);
    statusBar()->addWidget(grid);
    statusBar()->addWidget(zoom);

    statusBar()->addPermanentWidget(status);
}

// ============================================================
// Global Style
// ============================================================

void MainWindow::setupStyle()
{
    setStyleSheet(R"(

        /* =====================================================
           MAIN WINDOW
           ===================================================== */

        QMainWindow {
            background-color: #071521;
        }

        /* =====================================================
           MENU BAR
           ===================================================== */

        QMenuBar {
            background-color: #06111B;
            color: #A9DFFF;

            border-bottom: 1px solid #16394D;

            padding: 3px;
        }

        QMenuBar::item {
            padding: 7px 14px;
            background: transparent;
        }

        QMenuBar::item:selected {
            background-color: #102B3D;
        }

        QMenu {
            background-color: #0B1E2D;

            color: #BFE8FF;

            border: 1px solid #24546B;
        }

        QMenu::item {
            padding: 8px 25px;
        }

        QMenu::item:selected {
            background-color: #12384D;
        }

        /* =====================================================
           SIDEBAR
           ===================================================== */

        #sidebar {
            background-color: #081A28;

            border-right: 1px solid #17394D;
        }

        #appTitle {
            color: #E2F6FF;

            font-size: 20px;
            font-weight: bold;

            letter-spacing: 3px;
        }

        #appSubtitle {
            color: #4FAED5;

            font-size: 12px;
            font-weight: bold;

            letter-spacing: 5px;
        }

        #sectionLabel {
            color: #4E89A5;

            font-size: 10px;
            font-weight: bold;

            letter-spacing: 2px;

            margin-top: 5px;
            margin-bottom: 4px;
        }

        #newProjectButton {
            background-color: #0D3347;

            color: #8EDBFF;

            border: 1px solid #28627D;

            border-radius: 4px;

            padding: 9px;

            font-weight: bold;
        }

        #newProjectButton:hover {
            background-color: #12465E;
        }

        #projectButton,
        #pageButton {
            background-color: transparent;

            color: #8EBBD0;

            border: none;

            border-radius: 4px;

            padding: 9px;

            text-align: left;
        }

        #projectButton:hover,
        #pageButton:hover {
            background-color: #0D2A3B;

            color: #D5F3FF;
        }

        #versionLabel {
            color: #355D70;

            font-size: 9px;
        }

        /* =====================================================
           MAIN AREA
           ===================================================== */

        #mainArea {
            background-color: #071521;
        }

        /* =====================================================
           TOOLBAR
           ===================================================== */

        #toolbar {
            background-color: #091B29;

            border-bottom: 1px solid #17394D;
        }

        #toolButton {
            background-color: #0C2636;

            color: #8DBED3;

            border: 1px solid #1B4357;

            border-radius: 3px;

            padding: 6px 12px;
        }

        #toolButton:hover {
            background-color: #12384D;

            color: #D9F6FF;
        }

        #toolButton:pressed {
            background-color: #19516A;
        }

        #documentName {
            color: #6F9DB3;

            font-size: 11px;
        }

        /* =====================================================
           STATUS BAR
           ===================================================== */

        QStatusBar {
            background-color: #06111B;

            color: #62899B;

            border-top: 1px solid #17394D;
        }

        #statusText {
            color: #62899B;

            padding-left: 12px;
            padding-right: 20px;
        }

        #readyStatus {
            color: #57C7A0;

            padding-left: 15px;
            padding-right: 15px;
        }

    )");
}