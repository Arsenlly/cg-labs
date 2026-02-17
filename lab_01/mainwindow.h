#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QMessageBox>

#include "points.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(PointsStorage *points, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_buttonAppend1_clicked();
    void on_buttonAppend2_clicked();
    void on_buttonDelete_clicked();
    void on_buttonEdit_clicked();
    void on_buttonClear_clicked();
    void on_buttonSolve_clicked();

private:
    void setupTables();
    void refreshScene();
    void drawPoints();
    void add_row_in_table1(double x, double y);
    void add_row_in_table2(double x, double y);

    Ui::MainWindow *ui;
    PointsStorage *points_storage;
    QGraphicsScene *scene;
};
#endif // MAINWINDOW_H
