#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "transform.h"
#include "error.h"
#include "point.h"

#include <QMainWindow>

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
private slots:
    void on_buttonRotate_clicked();
    void on_buttonScale_clicked();
    void on_buttonMove_clicked();
    void on_buttonSetCenter_clicked();
    void on_buttonUndo_clicked();

private:
    void read_scale_data(scale_t &scale);
    void read_move_data(move_t &move);
    void read_rotate_data(double &angle);
    void read_center_data(point_t &center);
    void load_picture();
    err_t draw();

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
