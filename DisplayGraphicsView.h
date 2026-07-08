#pragma once

#include <QGraphicsView>

class QWheelEvent;

class DisplayGraphicsView : public QGraphicsView
{
public:
    explicit DisplayGraphicsView(QWidget* parent = nullptr);

protected:
    void wheelEvent(QWheelEvent* event) override;
};