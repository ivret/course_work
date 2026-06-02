#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#pragma once

#include <QGraphicsScene>

class FileManager
{
public:

    static void saveScene(QGraphicsScene* scene,
                          QString path);

    static void loadScene(QGraphicsScene* scene,
                          QString path);
};

#endif // FILEMANAGER_H
