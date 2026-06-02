#include "addshapecommand.h"

#include "AddShapeCommand.h"

AddShapeCommand::AddShapeCommand(
    QGraphicsScene* s,
    Shape* sh)
{
    scene = s;

    shape = sh;
}

void AddShapeCommand::execute()
{
    scene->addItem(shape);
}

void AddShapeCommand::undo()
{
    scene->removeItem(shape);
}
