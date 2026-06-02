#ifndef ADDSHAPECOMMAND_H
#define ADDSHAPECOMMAND_H

#pragma once

#include "Command.h"

#include "../Shapes/Shape.h"

#include <QGraphicsScene>

class AddShapeCommand : public Command
{
private:

    QGraphicsScene* scene;

    Shape* shape;

public:

    AddShapeCommand(QGraphicsScene* s,
                    Shape* sh);

    void execute() override;

    void undo() override;
};

#endif // ADDSHAPECOMMAND_H
