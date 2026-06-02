#include "lineshape.h"

#include <QJsonObject>

LineShape::LineShape(QLineF l)
{
    line = l;

    color = Qt::black;

    setFlags(ItemIsMovable |
             ItemIsSelectable);
}

QRectF LineShape::boundingRect() const
{
    return QRectF(
               line.p1(),
               line.p2())
        .normalized()
        .adjusted(-10,-10,10,10);
}

void LineShape::paint(QPainter *painter,
                      const QStyleOptionGraphicsItem *,
                      QWidget *)
{
    if(isSelected())
    {
        painter->setPen(
            QPen(Qt::red, 4));
    }
    else
    {
        painter->setPen(
            QPen(color, 3));
    }

    painter->drawLine(line);

    // resize handle
    if(isSelected())
    {
        painter->setBrush(Qt::blue);

        painter->drawRect(
            line.x2() - 5,
            line.y2() - 5,
            10,
            10);
    }
}

QString LineShape::getType()
{
    return "Line";
}

void LineShape::resizeShape(qreal factor)
{
    prepareGeometryChange();

    line.setP2(
        QPointF(
            line.x2() * factor,
            line.y2() * factor
            )
        );

    update(boundingRect());
}

QJsonObject LineShape::toJson()
{
    QJsonObject obj;

    obj["type"] = "line";

    obj["x1"] = line.x1();

    obj["y1"] = line.y1();

    obj["x2"] = line.x2();

    obj["y2"] = line.y2();

    obj["color"] = color.name();

    obj["sceneX"] = pos().x();

    obj["sceneY"] = pos().y();

    return obj;
}

bool LineShape::isResizeHandle(QPointF pos)
{
    QRectF handle(
        line.x2() - 5,
        line.y2() - 5,
        10,
        10);

    return handle.contains(pos);
}

void LineShape::mousePressEvent(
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

void LineShape::mouseMoveEvent(
    QGraphicsSceneMouseEvent *event)
{
    if(resizing)
    {
        prepareGeometryChange();

        QPointF delta =
            event->pos() - lastMousePos;

        line.setP2(
            QPointF(
                line.x2() + delta.x(),
                line.y2() + delta.y()
                )
            );

        lastMousePos = event->pos();

        update(boundingRect());
    }
    else
    {
        QGraphicsItem::mouseMoveEvent(event);
    }
}

void LineShape::mouseReleaseEvent(
    QGraphicsSceneMouseEvent *event)
{
    resizing = false;

    QGraphicsItem::mouseReleaseEvent(event);
}