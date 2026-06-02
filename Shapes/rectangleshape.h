#pragma once

#include "Shape.h"

#include <QPainter>
#include <QGraphicsSceneMouseEvent>

class RectangleShape : public Shape
{
private:

    QRectF rect;

    bool resizing = false;

    QPointF lastMousePos;

public:

    RectangleShape(QRectF r);

    QRectF boundingRect() const override;

    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *,
               QWidget *) override;

    QString getType() override;

    QJsonObject toJson() override;

    void resizeShape(qreal factor) override;

    bool isResizeHandle(QPointF pos);

protected:

    void mousePressEvent(
        QGraphicsSceneMouseEvent *event) override;

    void mouseMoveEvent(
        QGraphicsSceneMouseEvent *event) override;

    void mouseReleaseEvent(
        QGraphicsSceneMouseEvent *event) override;
};