#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "request.h"
#include "error.h"
#include "transform.h"
#include "point.h"
#include "math_utils.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Lab_02");

    QGraphicsScene *scene = new QGraphicsScene(this);
    scene->setSceneRect(-575, -400, 1150, 800);
    ui->graphicsView->scale(1, -1);
    ui->graphicsView->setScene(scene);

    load_picture();
}

MainWindow::~MainWindow()
{
    request_t request;
    request.type = EXIT;
    handle_request(request);

    delete ui;
}

err_t MainWindow::draw()
{
    request_t request;
    request.type = DRAW;
    request.scene = ui->graphicsView->scene();

    err_t rc = handle_request(request);
    return rc;
}

void MainWindow::read_rotate_data(double &angle)
{
    angle = to_radians(ui->rotate_angle->value());
}

void MainWindow::read_move_data(move_t &move)
{
    move.dx = ui->move_x->value();
    move.dy = ui->move_y->value();
}

void MainWindow::read_scale_data(scale_t &scale)
{
    scale.kx = ui->scale_x->value();
    scale.ky = ui->scale_y->value();
}

void MainWindow::read_center_data(point_t &center)
{
    center.x = ui->center_x->value();
    center.y = ui->center_y->value();
}

void MainWindow::load_picture()
{
    request_t request;
    request.type = LOAD;

    err_t rc = handle_request(request);
    if (rc)
        error_message(rc);
    else
    {
        rc = draw();
        if (rc)
            error_message(rc);
    }
}

void MainWindow::on_buttonRotate_clicked()
{
    request_t request;

    request.type = ROTATE;
    read_rotate_data(request.rotate_angle);

    err_t rc = handle_request(request);

    if (rc)
        error_message(rc);
    else
    {
        rc = draw();
        if (rc)
            error_message(rc);
    }
}

void MainWindow::on_buttonMove_clicked()
{
    request_t request;

    request.type = MOVE;
    read_move_data(request.move);

    err_t rc = handle_request(request);

    if (rc)
        error_message(rc);
    else
    {
        rc = draw();
        if (rc)
            error_message(rc);
    }
}

void MainWindow::on_buttonScale_clicked()
{
    request_t request;

    request.type = SCALE;
    read_scale_data(request.scale);

    err_t rc = handle_request(request);

    if (rc)
        error_message(rc);
    else
    {
        rc = draw();
        if (rc)
            error_message(rc);
    }
}

void MainWindow::on_buttonSetCenter_clicked()
{
    request_t request;

    request.type = SET_CENTER;
    read_center_data(request.center);

    err_t rc = handle_request(request);

    if (rc)
        error_message(rc);
    else
    {
        rc = draw();
        if (rc)
            error_message(rc);
    }
}

void MainWindow::on_buttonUndo_clicked()
{
    request_t request;

    request.type = UNDO;

    err_t rc = handle_request(request);

    if (rc)
        error_message(rc);
    else
    {
        rc = draw();
        if (rc)
            error_message(rc);
    }
}
