#include "DisplayGraphicsView.h"
#include <QWheelEvent>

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
