#include "RectangleShape.h"
#include <QJsonObject>

RectangleShape::RectangleShape(QRectF r)
{
    rect = r;

    color = Qt::transparent;

    setFlags(ItemIsMovable |
             ItemIsSelectable);
}

QRectF RectangleShape::boundingRect() const
{
    return rect.adjusted(-10,-10,10,10);
}

void RectangleShape::paint(QPainter *painter,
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

    painter->drawRect(rect);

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

QString RectangleShape::getType()
{
    return "Rectangle";
}

QJsonObject RectangleShape::toJson()
{
    QJsonObject obj;

    obj["type"] = "rect";

    obj["x"] = rect.x();

    obj["y"] = rect.y();

    obj["width"] = rect.width();

    obj["height"] = rect.height();

    obj["color"] = color.name();

    obj["sceneX"] = pos().x();

    obj["sceneY"] = pos().y();

    return obj;
}

void RectangleShape::resizeShape(qreal factor)
{
    rect.setWidth(rect.width() * factor);

    rect.setHeight(rect.height() * factor);

    update();
}

bool RectangleShape::isResizeHandle(QPointF pos)
{
    QRectF handle(
        rect.right() - 10,
        rect.bottom() - 10,
        10,
        10);

    return handle.contains(pos);
}

void RectangleShape::mousePressEvent(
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

void RectangleShape::mouseMoveEvent(
    QGraphicsSceneMouseEvent *event)
{
    if(resizing)
    {
        QPointF delta =
            event->pos() - lastMousePos;
        prepareGeometryChange();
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

void RectangleShape::mouseReleaseEvent(
    QGraphicsSceneMouseEvent *event)
{
    resizing = false;

    QGraphicsItem::mouseReleaseEvent(event);
}