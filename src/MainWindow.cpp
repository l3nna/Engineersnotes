#include "MainWindow.h"
#include "Canvas/BlueprintCanvas.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QMenuBar>
#include <QMenu>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("EngineerNotebook");
    resize(1200, 800);

    setupMenuBar();
    setupUI();
    setupStyle();
}

void MainWindow::setupMenuBar()
{
    QMenu *fileMenu = menuBar()->addMenu("File");
    QMenu *editMenu = menuBar()->addMenu("Edit");
    QMenu *viewMenu = menuBar()->addMenu("View");
    QMenu *insertMenu = menuBar()->addMenu("Insert");
    QMenu *toolsMenu = menuBar()->addMenu("Tools");

    fileMenu->addAction("New Project");
    fileMenu->addAction("Open Project");
    fileMenu->addSeparator();
    fileMenu->addAction("Exit");

    editMenu->addAction("Undo");
    editMenu->addAction("Redo");

    viewMenu->addAction("Zoom In");
    viewMenu->addAction("Zoom Out");

    insertMenu->addAction("Text");
    insertMenu->addAction("Image");
    insertMenu->addAction("Shape");

    toolsMenu->addAction("Settings");
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // =========================
    // LEFT SIDEBAR
    // =========================

    QFrame *sidebar = new QFrame();
    sidebar->setFixedWidth(240);

    QVBoxLayout *sidebarLayout = new QVBoxLayout(sidebar);

    QLabel *projectsTitle = new QLabel("PROJECTS");

    QPushButton *newProjectButton =
        new QPushButton("+  New Project");

    QPushButton *robotButton =
        new QPushButton("Robot");

    QPushButton *electronicsButton =
        new QPushButton("Electronics");

    QPushButton *physicsButton =
        new QPushButton("Physics");

    sidebarLayout->addWidget(projectsTitle);
    sidebarLayout->addSpacing(10);

    sidebarLayout->addWidget(newProjectButton);

    sidebarLayout->addSpacing(20);

    sidebarLayout->addWidget(robotButton);
    sidebarLayout->addWidget(electronicsButton);
    sidebarLayout->addWidget(physicsButton);

    sidebarLayout->addStretch();

    // =========================
    // MAIN AREA
    // =========================

   QFrame *canvasArea = new QFrame();

QVBoxLayout *canvasLayout = new QVBoxLayout(canvasArea);

canvasLayout->setContentsMargins(0, 0, 0, 0);

BlueprintCanvas *canvas = new BlueprintCanvas();

canvasLayout->addWidget(canvas);
    // =========================
    // ADD TO MAIN WINDOW
    // =========================

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(canvasArea);
}

void MainWindow::setupStyle()
{
    setStyleSheet(R"(
        QMainWindow {
            background-color: #071A2B;
        }

        QMenuBar {
            background-color: #061522;
            color: #9ED8FF;
            border-bottom: 1px solid #1C4B66;
        }

        QMenuBar::item {
            padding: 6px 12px;
        }

        QMenuBar::item:selected {
            background-color: #123B52;
        }

        QMenu {
            background-color: #0A2032;
            color: #B9E3FF;
            border: 1px solid #1C4B66;
        }

        QMenu::item:selected {
            background-color: #123B52;
        }

        QFrame {
            background-color: #081C2C;
        }

        QLabel {
            color: #A9DFFF;
        }

        QPushButton {
            background-color: #0C2A3D;
            color: #A9DFFF;
            border: 1px solid #1C4B66;
            padding: 8px;
            text-align: left;
        }

        QPushButton:hover {
            background-color: #123B52;
        }

        QPushButton:pressed {
            background-color: #174B66;
        }
    )");
}