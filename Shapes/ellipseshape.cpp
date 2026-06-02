#include "ellipseshape.h"

#include <QJsonObject>

EllipseShape::EllipseShape(QRectF r)
{
    rect = r;

    color = Qt::transparent;

    setFlags(ItemIsMovable |
             ItemIsSelectable);
}

QRectF EllipseShape::boundingRect() const
{
    return rect.adjusted(-10,-10,10,10);
}

void EllipseShape::paint(QPainter *painter,
                         const QStyleOptionGraphicsItem *,
                         QWidget *)
{
    if(isSelected())
    {
        painter->setPen(
            QPen(Qt::red, 3));
    }
    else
    {
        painter->setPen(
            QPen(Qt::black, 2));
    }

    painter->setBrush(color);

    painter->drawEllipse(rect);

    // resize handle
    if(isSelected())
    {
        painter->setBrush(Qt::blue);

        painter->drawRect(
            rect.right() - 10,
            rect.bottom() - 10,
            10,
            10);
    }
}

QString EllipseShape::getType()
{
    return "Ellipse";
}

void EllipseShape::resizeShape(qreal factor)
{
    prepareGeometryChange();

    rect.setWidth(rect.width() * factor);

    rect.setHeight(rect.height() * factor);

    update(boundingRect());
}

QJsonObject EllipseShape::toJson()
{
    QJsonObject obj;

    obj["type"] = "ellipse";

    obj["x"] = rect.x();

    obj["y"] = rect.y();

    obj["width"] = rect.width();

    obj["height"] = rect.height();

    obj["color"] = color.name();

    obj["sceneX"] = pos().x();

    obj["sceneY"] = pos().y();

    return obj;
}

bool EllipseShape::isResizeHandle(QPointF pos)
{
    QRectF handle(
        rect.right() - 10,
        rect.bottom() - 10,
        10,
        10);

    return handle.contains(pos);
}

void EllipseShape::mousePressEvent(
    QGraphicsSceneMouseEvent *event)
{
    if(isResizeHandle(event->pos()))
    {
        resizing = true;

        lastMousePos = event->pos();
    }
    else
    {
        QGraphicsItem::mousePressEvent(event);
    }
}

void EllipseShape::mouseMoveEvent(
    QGraphicsSceneMouseEvent *event)
{
    if(resizing)
    {
        prepareGeometryChange();

        QPointF delta =
            event->pos() - lastMousePos;

        rect.setWidth(
            rect.width() + delta.x());

        rect.setHeight(
            rect.height() + delta.y());

        if(rect.width() < 20)
            rect.setWidth(20);

        if(rect.height() < 20)
            rect.setHeight(20);

        lastMousePos = event->pos();

        update(boundingRect());
    }
    else
    {
        QGraphicsItem::mouseMoveEvent(event);
    }
}

void EllipseShape::mouseReleaseEvent(
    QGraphicsSceneMouseEvent *event)
{
    resizing = false;

    QGraphicsItem::mouseReleaseEvent(event);
}