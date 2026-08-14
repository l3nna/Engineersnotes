#include <QApplication>

#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("EngineerNotebook");
    app.setApplicationDisplayName("EngineerNotebook");
    app.setOrganizationName("EngineerNotebook");

    MainWindow window;
    window.show();

    return app.exec();
}