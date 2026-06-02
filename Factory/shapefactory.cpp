#include "shapefactory.h"

#include "ShapeFactory.h"

#include "../Shapes/RectangleShape.h"
#include "../Shapes/EllipseShape.h"
#include "../Shapes/LineShape.h"

Shape* ShapeFactory::createShape(QString type)
{
    if(type == "rect")
    {
        return new RectangleShape(
            QRectF(0,0,200,100));
    }

    if(type == "ellipse")
    {
        return new EllipseShape(
            QRectF(0,0,200,100));
    }

    if(type == "line")
    {
        return new LineShape(
            QLineF(0,0,200,100));
    }

    return nullptr;
}
