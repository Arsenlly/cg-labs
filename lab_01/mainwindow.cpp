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
    setWindowTitle("Лабораторная работа 1 - геометрическая задача");
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 1170, 660);
    ui->graphicsView->scale(1, -1);
    ui->graphicsView->setScene(scene);
    setupTables();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::drawPoints()
{
    int n_1 = points_storage->firstPointsSet.size();
    int n_2 = points_storage->secondPointsSet.size();
    for (int i = 0;i < n_1;i++)
    {
        scene->addEllipse(points_storage->firstPointsSet[i].x-4, points_storage->firstPointsSet[i].y-4, 4, 4, QPen(Qt::red, 2), QBrush(Qt::red));
        QString info = QString("%1: (%2, %3)").arg(i).arg(points_storage->firstPointsSet[i].x).arg(points_storage->firstPointsSet[i].y);
        QGraphicsTextItem* text = scene->addText(info);
        text->setPos(points_storage->firstPointsSet[i].x + 10, points_storage->firstPointsSet[i].y - 10);
        text->setDefaultTextColor(Qt::red);
        QTransform transform;
        transform.scale(1, -1);
        text->setTransform(transform);
    }
    for (int i = 0;i < n_2;i++)
    {
        scene->addEllipse(points_storage->secondPointsSet[i].x-4, points_storage->secondPointsSet[i].y-4, 4, 4, QPen(Qt::blue, 2), QBrush(Qt::blue));
        QString info = QString("%1: (%2, %3)").arg(i).arg(points_storage->secondPointsSet[i].x).arg(points_storage->secondPointsSet[i].y);
        QGraphicsTextItem* text = scene->addText(info);
        text->setPos(points_storage->secondPointsSet[i].x + 10, points_storage->secondPointsSet[i].y - 10);
        text->setDefaultTextColor(Qt::blue);
        QTransform transform;
        transform.scale(1, -1);
        text->setTransform(transform);
    }
}

void MainWindow::refreshScene()
{
    scene->clear();
    drawPoints();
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

    scene->addEllipse(x-4, y-4, 4, 4, QPen(Qt::red, 2), QBrush(Qt::red));

    QString info = QString("%1: (%2, %3)").arg(points_storage->firstPointsSet.size() - 1).arg(x).arg(y);
    QGraphicsTextItem* text = scene->addText(info);
    text->setPos(x + 10, y - 10);
    text->setDefaultTextColor(Qt::red);
    QTransform transform;
    transform.scale(1, -1);
    text->setTransform(transform);

    add_row_in_table1(x, y);
}

void MainWindow::on_buttonAppend2_clicked()
{
    double x = ui->XSpinBox->value();
    double y = ui->YSpinBox->value();
    add_point_2_set(points_storage, x, y);

    scene->addEllipse(x-4, y-4, 4, 4, QPen(Qt::blue, 2), QBrush(Qt::blue));
    QString info = QString("%1: (%2, %3)").arg(points_storage->secondPointsSet.size() - 1).arg(x).arg(y);
    QGraphicsTextItem* text = scene->addText(info);
    text->setPos(x + 10, y - 10);
    text->setDefaultTextColor(Qt::blue);
    QTransform transform;
    transform.scale(1, -1);
    text->setTransform(transform);


    add_row_in_table2(x, y);
}

void MainWindow::on_buttonDelete_clicked()
{
    int row1 = ui->tableSet1->currentRow();
    int row2 = ui->tableSet2->currentRow();
    if (row1 != -1)
    {
        points_storage->firstPointsSet.erase(points_storage->firstPointsSet.begin() + row1);
        ui->tableSet1->setRowCount(0);
        for (int i = 0;i < points_storage->firstPointsSet.size();i++)
            add_row_in_table1(points_storage->firstPointsSet[i].x, points_storage->firstPointsSet[i].y);
    }
    else if (row2 != -1)
    {
        points_storage->secondPointsSet.erase(points_storage->secondPointsSet.begin() + row2);
        ui->tableSet2->setRowCount(0);
        for (int i = 0;i < points_storage->secondPointsSet.size();i++)
            add_row_in_table2(points_storage->secondPointsSet[i].x, points_storage->secondPointsSet[i].y);
    }
    refreshScene();
}

void MainWindow::on_buttonClear_clicked()
{
    points_storage->firstPointsSet.clear();
    points_storage->secondPointsSet.clear();
    scene->clear();
    ui->tableSet1->setRowCount(0);
    ui->tableSet2->setRowCount(0);
}

void MainWindow::on_buttonEdit_clicked()
{
    double x = ui->XSpinBox->value();
    double y = ui->YSpinBox->value();
    int row1 = ui->tableSet1->currentRow();
    int row2 = ui->tableSet2->currentRow();
    if (row1 != -1)
    {
        points_storage->firstPointsSet[row1].x = x;
        points_storage->firstPointsSet[row1].y = y;
        ui->tableSet1->setRowCount(0);
        for (int i = 0;i < points_storage->firstPointsSet.size();i++)
            add_row_in_table1(points_storage->firstPointsSet[i].x, points_storage->firstPointsSet[i].y);
    }
    else if (row2 != -1)
    {
        points_storage->secondPointsSet[row2].x = x;
        points_storage->secondPointsSet[row2].y = y;
        ui->tableSet2->setRowCount(0);
        for (int i = 0;i < points_storage->secondPointsSet.size();i++)
            add_row_in_table2(points_storage->secondPointsSet[i].x, points_storage->secondPointsSet[i].y);
    }
    refreshScene();
}

void MainWindow::on_buttonSolve_clicked()
{
    Circle circle;

    refreshScene();

    if (points_storage->secondPointsSet.size() == 0 || points_storage->firstPointsSet.size() < 3)
        QMessageBox::critical(this, "Ошибка", "Недостаточно точек для решения задачи");
    else
    {
        if (search_circle(points_storage, &circle))
        {
            scene->addEllipse(
                circle.center.x - circle.radius,
                circle.center.y - circle.radius,
                circle.radius * 2,
                circle.radius * 2,
                QPen(Qt::black, 2),
                QBrush(Qt::NoBrush));
        }
        else
        {
            QMessageBox::critical(this, "Ошибка", "Окружность не найдена");
        }
    }
}
