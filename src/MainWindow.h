#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class BlueprintCanvas;
class TextEditor;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    void setupUI();
    void setupConnections();
    void applyApplicationStyle();

    BlueprintCanvas *canvas = nullptr;
    TextEditor *textEditor = nullptr;
    QLabel *statusLabel = nullptr;
};

#endif // MAINWINDOW_H