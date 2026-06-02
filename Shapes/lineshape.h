#ifndef LINESHAPE_H
#define LINESHAPE_H

#pragma once

#include "Shape.h"

#include <QPainter>
#include <QGraphicsSceneMouseEvent>

class LineShape : public Shape
{
private:

    QLineF line;

    bool resizing = false;

    QPointF lastMousePos;

public:

    LineShape(QLineF l);

    QJsonObject toJson() override;

    QRectF boundingRect() const override;

    void resizeShape(qreal factor) override;

    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *,
               QWidget *) override;

    QString getType() override;

    bool isResizeHandle(QPointF pos);

protected:

    void mousePressEvent(
        QGraphicsSceneMouseEvent *event) override;

    void mouseMoveEvent(
        QGraphicsSceneMouseEvent *event) override;

    void mouseReleaseEvent(
        QGraphicsSceneMouseEvent *event) override;
};

#endif // LINESHAPE_H