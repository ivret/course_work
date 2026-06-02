#ifndef ELLIPSESHAPE_H
#define ELLIPSESHAPE_H

#pragma once

#include "Shape.h"

#include <QPainter>
#include <QGraphicsSceneMouseEvent>

class EllipseShape : public Shape
{
private:

    QRectF rect;

    bool resizing = false;

    QPointF lastMousePos;

public:

    EllipseShape(QRectF r);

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

#endif // ELLIPSESHAPE_H