#ifndef BLUEPRINTCANVAS_H
#define BLUEPRINTCANVAS_H

#include <QWidget>

class BlueprintCanvas : public QWidget
{
public:
    explicit BlueprintCanvas(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif