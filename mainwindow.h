#pragma once

#include <QMainWindow>
#include <stack>
#include "Commands/Command.h"
#include <QGraphicsScene>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QGraphicsScene* scene;
    std::stack<Command*> undoStack;

    std::stack<Command*> redoStack;
private slots:

    void on_btnRect_clicked();

    void on_btnEllipse_clicked();

    void on_btnLine_clicked();

    void on_btnColor_clicked();

    void on_btnIncrease_clicked();

    void on_btnDecrease_clicked();

    void on_btnSave_clicked();

    void on_btnLoad_clicked();

    void on_btnUndo_clicked();
    void on_btnRedo_clicked();
    void on_btnDelete_clicked();
    void on_comboBox_currentTextChanged(const QString &text);

protected:

    void wheelEvent(QWheelEvent *event) override;

};