#ifndef SHAPE_H
#define SHAPE_H
#pragma once

#include <QGraphicsItem>
#include <QColor>
#include <QJsonObject>

class Shape : public QGraphicsItem
{
protected:
    QColor color;

public:
    virtual QString getType() = 0;
    virtual QJsonObject toJson() = 0;
    void setColor(QColor c)
    {
        color = c;
        update();
    }

    QColor getColor()
    {
        return color;
    }

    virtual void resizeShape(qreal factor) = 0;

    virtual ~Shape() {}
};
#endif // SHAPE_H
