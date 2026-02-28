#ifndef QT_DRAW_H
#define QT_DRAW_H

#include "point.h"
#include "error.h"

#include <QGraphicsScene>

struct qt_line_t
{
    double x1;
    double y1;
    double x2;
    double y2;
};

struct qt_point_t
{
    double x;
    double y;
};

void init_qt_line(qt_line_t &qt_line, const point_t point1, const point_t point2);
void clear_scene(QGraphicsScene *scene);
err_t draw_qt_line(const qt_line_t &qt_line, QGraphicsScene *scene);
err_t draw_qt_point(const point_t &point, QGraphicsScene *scene);

#endif // QT_DRAW_H
