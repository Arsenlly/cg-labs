#include "draw.h"
#include "qt_draw.h"
#include "point.h"
#include "line.h"
#include "error.h"
#include "picture.h"

#include <QGraphicsScene>

err_t draw_line(const line_t &line, const points_arr_t &points, QGraphicsScene *scene)
{
    if (!points.arr || points.len == 0)
        return ERR_NO_POINTS;
    else if (!scene)
        return ERR_NO_SCENE;

    point_t point_start = points.arr[line.point_start];
    point_t point_end = points.arr[line.point_end];

    qt_line_t qt_line;
    init_qt_line(qt_line, point_start, point_end);

    err_t rc = ERR_OK;
    rc = draw_qt_line(qt_line, scene);
    return rc;
}

err_t draw_lines(const lines_arr_t &lines, const points_arr_t &points, QGraphicsScene *scene)
{
    if (!lines.arr || lines.len == 0)
        return ERR_NO_LINES;
    else if (!points.arr || points.len == 0)
        return ERR_NO_POINTS;
    else if (!scene)
        return ERR_NO_SCENE;

    err_t rc = ERR_OK;
    for (int i = 0;!rc && i < lines.len;i++)
    {
        rc = draw_line(lines.arr[i], points, scene);
    }

    return rc;
}

err_t draw_point(const point_t &point, QGraphicsScene *scene)
{
    if (!scene)
        return ERR_NO_SCENE;
    err_t rc = draw_qt_point(point, scene);

    return rc;
}

err_t draw_picture(const picture_t &picture, QGraphicsScene *scene)
{
    if (!scene)
        return ERR_NO_SCENE;

    clear_scene(scene);

    err_t rc = draw_lines(picture.lines, picture.points, scene);

    if (!rc)
        rc = draw_point(picture.center, scene);

    if (rc)
        clear_scene(scene);
    return rc;
}
