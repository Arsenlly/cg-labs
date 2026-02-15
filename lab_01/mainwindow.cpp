#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "points.h"
#include "geometry.h"

MainWindow::MainWindow(PointsStorage *points, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , points_storage(points)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 1270, 760);
    ui->graphicsView->scale(1, -1);
    ui->graphicsView->setScene(scene);
    setupTables();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupTables()
{
    ui->tableSet1->verticalHeader()->setVisible(false);
    ui->tableSet2->verticalHeader()->setVisible(false);
    ui->tableSet1->setColumnCount(3);
    ui->tableSet2->setColumnCount(3);
    QStringList headers;
    headers << "№" << "X" << "Y";
    ui->tableSet1->setHorizontalHeaderLabels(headers);
    ui->tableSet2->setHorizontalHeaderLabels(headers);
    ui->tableSet1->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableSet2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::add_row_in_table1(double x, double y)
{
    int row = ui->tableSet1->rowCount();
    ui->tableSet1->insertRow(row);
    ui->tableSet1->setItem(row, 0, new QTableWidgetItem(QString::number(row)));
    ui->tableSet1->setItem(row, 1, new QTableWidgetItem(QString::number(x)));
    ui->tableSet1->setItem(row, 2, new QTableWidgetItem(QString::number(y)));
}

void MainWindow::add_row_in_table2(double x, double y)
{
    int row = ui->tableSet2->rowCount();
    ui->tableSet2->insertRow(row);
    ui->tableSet2->setItem(row, 0, new QTableWidgetItem(QString::number(row)));
    ui->tableSet2->setItem(row, 1, new QTableWidgetItem(QString::number(x)));
    ui->tableSet2->setItem(row, 2, new QTableWidgetItem(QString::number(y)));
}

void MainWindow::on_buttonAppend1_clicked()
{
    double x = ui->XSpinBox->value();
    double y = ui->YSpinBox->value();
    add_point_1_set(points_storage, x, y);

    scene->addEllipse(x-4, y-4, 8, 8, QPen(Qt::red, 2), QBrush(Qt::red));

    add_row_in_table1(x, y);
}

void MainWindow::on_buttonAppend2_clicked()
{
    double x = ui->XSpinBox->value();
    double y = ui->YSpinBox->value();
    add_point_2_set(points_storage, x, y);

    scene->addEllipse(x-4, y-4, 8, 8, QPen(Qt::blue, 2), QBrush(Qt::blue));

    add_row_in_table2(x, y);
}

void MainWindow::on_buttonSolve_clicked()
{
    Circle circle;
    if (points_storage->firstPointsSet.size() < 3)
        QMessageBox::critical(this, "Ошибка", "Недостаточно точек для построения окружности");

    if (points_storage->secondPointsSet.size() == 0)
        QMessageBox::critical(this, "Ошибка", "Во втором множестве нет точек");


    if (search_circle(points_storage, &circle))
    {
        // рисовать круг
        scene->addEllipse(
            circle.center.x - circle.radius,
            circle.center.y - circle.radius,
            circle.radius * 2,
            circle.radius * 2,
            QPen(Qt::green, 2),
            QBrush(Qt::NoBrush));
    }
    else
    {
        QMessageBox::critical(this, "Ошибка", "Окружность не найдена");
    }
}



