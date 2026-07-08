#include "DisplayGraphicsView.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QPen>
#include <QDebug>
#include <QFont>
DisplayGraphicsView::DisplayGraphicsView(QWidget* parent)
    : QGraphicsView(parent)
{
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    setDragMode(QGraphicsView::ScrollHandDrag);
}

void DisplayGraphicsView::wheelEvent(QWheelEvent* event)
{
    const double zoomFactor = 1.15;

    if (event->angleDelta().y() > 0)
    {
        scale(zoomFactor, zoomFactor);
    }
    else
    {
        scale(1.0 / zoomFactor, 1.0 / zoomFactor);
    }
}

void DisplayGraphicsView::setMeasurementMode(bool enabled)
{
    measurementMode = enabled;

    if (measurementMode)
        setDragMode(QGraphicsView::NoDrag);
    else
        setDragMode(QGraphicsView::ScrollHandDrag);
}

void DisplayGraphicsView::clearMeasurements()
{
    for (QGraphicsItem* item : annotations)
    {
        scene()->removeItem(item);
        delete item;
    }

    annotations.clear();
}

void DisplayGraphicsView::mousePressEvent(QMouseEvent* event)
{
    if (measurementMode && event->button() == Qt::LeftButton)
    {
        startPoint = mapToScene(event->pos());

        QGraphicsItem* item = scene()->itemAt(
            startPoint,
            transform());

        if (item == nullptr)
        {
            return;
        }

        QPen pen(Qt::red, 2);
        pen.setCosmetic(true);

        measurementLine = scene()->addLine(
            QLineF(startPoint, startPoint),
            pen);

        return;
    }

    QGraphicsView::mousePressEvent(event);
}

void DisplayGraphicsView::mouseMoveEvent(QMouseEvent* event)
{
    if (measurementMode && measurementLine)
    {
        QPointF currentPoint = mapToScene(event->pos());

        measurementLine->setLine(
            QLineF(startPoint, currentPoint));

        return;
    }

    QGraphicsView::mouseMoveEvent(event);
}

void DisplayGraphicsView::mouseReleaseEvent(QMouseEvent* event)
{
    if (measurementMode &&
        measurementLine &&
        event->button() == Qt::LeftButton)
    {
        QPointF endPoint = mapToScene(event->pos());

        measurementLine->setLine(
            QLineF(startPoint, endPoint));

        double distance =
            QLineF(startPoint, endPoint).length();

        if (distance < 2.0)
        {
            scene()->removeItem(measurementLine);
            delete measurementLine;
            measurementLine = nullptr;

            return;
        }

        QString distanceText =
            QString::number(distance, 'f', 1) + " px";

        QFont font;
        font.setPointSize(14);
        font.setBold(true);

        measurementText = scene()->addText(
            distanceText,
            font);

        measurementText->setDefaultTextColor(Qt::yellow);
        measurementText->setPos(endPoint);

        annotations.append(measurementLine);
        annotations.append(measurementText);

        measurementLine = nullptr;
        measurementText = nullptr;

        return;
    }

    QGraphicsView::mouseReleaseEvent(event);
}