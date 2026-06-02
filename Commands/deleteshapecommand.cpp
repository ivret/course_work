#include "deleteshapecommand.h"

#include "DeleteShapeCommand.h"

DeleteShapeCommand::DeleteShapeCommand(
    QGraphicsScene* s,
    Shape* sh)
{
    scene = s;

    shape = sh;
}

void DeleteShapeCommand::execute()
{
    scene->removeItem(shape);
}

void DeleteShapeCommand::undo()
{
    scene->addItem(shape);
}
