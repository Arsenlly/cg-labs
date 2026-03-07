#include "qt_draw.h"
#include "point.h"

#include <QGraphicsScene>

void init_qt_line(qt_line_t &qt_line, const point_t point1, const point_t point2)
{
    qt_line.x1 = point1.x;
    qt_line.y1 = point1.y;
    qt_line.x2 = point2.x;
    qt_line.y2 = point2.y;
}

void clear_scene(QGraphicsScene *scene)
{
    scene->clear();
}

err_t draw_qt_line(const qt_line_t &qt_line, QGraphicsScene *scene)
{
    if (!scene)
        return ERR_NO_SCENE;
    scene->addLine(qt_line.x1, qt_line.y1, qt_line.x2, qt_line.y2, QPen(Qt::blue));
    return ERR_OK;
}


err_t draw_qt_point(const point_t &point, QGraphicsScene *scene)
{
    if (!scene)
        return ERR_NO_SCENE;
    scene->addEllipse(point.x - 2, point.y - 2, 4, 4, QPen(Qt::red), QBrush(Qt::red));
    return ERR_OK;
}
