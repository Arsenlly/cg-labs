#ifndef PICTURE_H
#define PICTURE_H

#include "point.h"
#include "line.h"
#include "transform.h"
#include "error.h"

#include <QGraphicsScene>

struct picture_t
{
    point_t center;
    points_arr_t points;
    lines_arr_t lines;
};

picture_t create_picture();
void free_picture(picture_t &picture);
err_t load_picture(picture_t &picture);
err_t move_picture(picture_t &picture, const move_t &move);
err_t scale_picture(picture_t &picture, const scale_t &scale);
err_t rotate_picture(picture_t &picture, const double angle);
void set_center_picture(picture_t &picture, const point_t &center);
err_t undo_picture(picture_t &picture, const last_transform_t &last_transform);

#endif // PICTURE_H
