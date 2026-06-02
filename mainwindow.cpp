#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "Factory/shapefactory.h"
#include <QColorDialog>
#include "Shapes/Shape.h"
#include "Shapes/RectangleShape.h"
#include "FileSystem/FileManager.h"
#include <QFileDialog>
#include "Commands/AddShapeCommand.h"
#include "Commands/DeleteShapeCommand.h"
#include <QWheelEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->comboBox->addItem("File");
    ui->comboBox->addItem("Save");
    ui->comboBox->addItem("Load");

    scene = new QGraphicsScene(this);

    ui->graphicsView->setScene(scene);

}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::on_btnRect_clicked()
{
    Shape* shape =
        ShapeFactory::createShape("rect");

    Command* cmd =
        new AddShapeCommand(scene, shape);

    cmd->execute();

    undoStack.push(cmd);
}

void MainWindow::on_btnEllipse_clicked()
{
    Shape* shape =
        ShapeFactory::createShape("ellipse");

    Command* cmd =
        new AddShapeCommand(scene, shape);

    cmd->execute();

    undoStack.push(cmd);
}

void MainWindow::on_btnLine_clicked()
{
    Shape* shape =
        ShapeFactory::createShape("line");

    Command* cmd =
        new AddShapeCommand(scene, shape);

    cmd->execute();

    undoStack.push(cmd);
}
void MainWindow::on_btnColor_clicked()
{
    QList<QGraphicsItem*> selected =
        scene->selectedItems();

    if(selected.isEmpty())
        return;

    QColor color =
        QColorDialog::getColor();

    if(!color.isValid())
        return;

    Shape* shape =
        dynamic_cast<Shape*>(selected[0]);

    if(shape)
    {
        shape->setColor(color);
    }
}
void MainWindow::on_btnIncrease_clicked()
{
    QList<QGraphicsItem*> selected =
        scene->selectedItems();

    if(selected.isEmpty())
        return;

    Shape* shape =
        dynamic_cast<Shape*>(selected[0]);

    if(shape)
    {
        shape->resizeShape(1.2);
    }
}
void MainWindow::on_btnDecrease_clicked()
{
    QList<QGraphicsItem*> selected =
        scene->selectedItems();

    if(selected.isEmpty())
        return;

    Shape* shape =
        dynamic_cast<Shape*>(selected[0]);

    if(shape)
    {
        shape->resizeShape(0.8);
    }
}
void MainWindow::on_btnSave_clicked()
{
    QString path =
        QFileDialog::getSaveFileName(
            this,
            "Save File",
            "",
            "JSON (*.json)"
            );

    if(path.isEmpty())
        return;

    FileManager::saveScene(scene, path);
}
void MainWindow::on_btnLoad_clicked()
{
    QString path =
        QFileDialog::getOpenFileName(
            this,
            "Open File",
            "",
            "JSON (*.json)"
            );

    if(path.isEmpty())
        return;

    FileManager::loadScene(scene, path);
}
void MainWindow::on_btnUndo_clicked()
{
    if(undoStack.empty())
        return;

    Command* cmd =
        undoStack.top();

    undoStack.pop();

    cmd->undo();

    redoStack.push(cmd);
}
void MainWindow::on_btnRedo_clicked()
{
    if(redoStack.empty())
        return;

    Command* cmd =
        redoStack.top();

    redoStack.pop();

    cmd->execute();

    undoStack.push(cmd);
}
void MainWindow::on_btnDelete_clicked()
{
    QList<QGraphicsItem*> selected =
        scene->selectedItems();

    if(selected.isEmpty())
        return;

    Shape* shape =
        dynamic_cast<Shape*>(selected[0]);

    if(!shape)
        return;

    Command* cmd =
        new DeleteShapeCommand(
            scene,
            shape);

    cmd->execute();

    undoStack.push(cmd);
}
void MainWindow::wheelEvent(QWheelEvent *event)
{
    if(event->angleDelta().y() > 0)
    {
        ui->graphicsView->scale(1.1, 1.1);
    }
    else
    {
        ui->graphicsView->scale(0.9, 0.9);
    }
}

void MainWindow::on_comboBox_currentTextChanged(const QString &text)
{
    if(text == "Save")
    {
        on_btnSave_clicked();
    }

    else if(text == "Load")
    {
        on_btnLoad_clicked();
    }

    ui->comboBox->setCurrentIndex(0);
}
