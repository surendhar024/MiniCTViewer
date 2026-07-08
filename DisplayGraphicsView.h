#pragma once

#include <QGraphicsView>
#include <QGraphicsLineItem>
#include <QGraphicsTextItem>
#include <QList>
#include <QGraphicsItem>
class QWheelEvent;

class DisplayGraphicsView : public QGraphicsView
{
public:
    explicit DisplayGraphicsView(QWidget* parent = nullptr);
    void setMeasurementMode(bool enabled);
    void clearMeasurements();
private:
    bool measurementMode = false;
    QPointF startPoint;
    QGraphicsLineItem* measurementLine = nullptr;
    QGraphicsTextItem* measurementText = nullptr;
    QList<QGraphicsItem*> annotations;
protected:
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
};