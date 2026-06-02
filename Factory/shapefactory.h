#ifndef SHAPEFACTORY_H
#define SHAPEFACTORY_H

#pragma once

#include "../Shapes/Shape.h"

class ShapeFactory
{
public:
    static Shape* createShape(QString type);
};

#endif // SHAPEFACTORY_H
