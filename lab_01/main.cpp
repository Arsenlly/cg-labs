#include "mainwindow.h"
#include "points.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    PointsStorage points;

    QApplication a(argc, argv);
    MainWindow w(&points);
    w.show();
    return a.exec();
}
