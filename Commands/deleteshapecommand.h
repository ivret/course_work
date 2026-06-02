#ifndef DELETESHAPECOMMAND_H
#define DELETESHAPECOMMAND_H

#pragma once

#include "Command.h"

#include "../Shapes/Shape.h"

#include <QGraphicsScene>

class DeleteShapeCommand : public Command
{
private:

    QGraphicsScene* scene;

    Shape* shape;

public:

    DeleteShapeCommand(QGraphicsScene* s,
                       Shape* sh);

    void execute() override;

    void undo() override;
};

#endif // DELETESHAPECOMMAND_H
