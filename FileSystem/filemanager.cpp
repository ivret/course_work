#include "FileManager.h"

#include "../Shapes/Shape.h"
#include "../Factory/ShapeFactory.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

void FileManager::saveScene(QGraphicsScene* scene,
                            QString path)
{
    QJsonArray array;

    QList<QGraphicsItem*> items =
        scene->items();

    for(QGraphicsItem* item : items)
    {
        Shape* shape =
            dynamic_cast<Shape*>(item);

        if(shape)
        {
            array.append(shape->toJson());
        }
    }

    QJsonDocument doc(array);

    QFile file(path);

    if(file.open(QIODevice::WriteOnly))
    {
        file.write(doc.toJson());

        file.close();
    }
}
void FileManager::loadScene(QGraphicsScene* scene,
                            QString path)
{
    QFile file(path);

    if(!file.open(QIODevice::ReadOnly))
        return;

    QByteArray data = file.readAll();

    file.close();

    QJsonDocument doc =
        QJsonDocument::fromJson(data);

    QJsonArray array = doc.array();

    scene->clear();

    for(QJsonValue val : array)
    {
        QJsonObject obj = val.toObject();

        QString type =
            obj["type"].toString();

        Shape* shape =
            ShapeFactory::createShape(type);

        if(!shape)
            continue;

        shape->setPos(
            obj["sceneX"].toDouble(),
            obj["sceneY"].toDouble()
            );

        QColor c(
            obj["color"].toString());

        shape->setColor(c);

        scene->addItem(shape);
    }
}
