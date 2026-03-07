#include "point.h"
#include "line.h"
#include "picture.h"
#include "error.h"
#include "transform.h"

#include <stdio.h>

#include "QGraphicsScene"


void init_picture(picture_t &picture)
{
    init_point(picture.center);
    init_points(picture.points);
    init_lines(picture.lines);
}

picture_t create_picture()
{
    picture_t picture;
    init_picture(picture);
    return picture;
}

void free_picture(picture_t &picture)
{
    init_point(picture.center);
    free_points(picture.points);
    free_lines(picture.lines);
}

err_t read_picture(picture_t &picture, FILE *file)
{
    init_picture(picture);
    err_t rc = ERR_OK;

    rc = read_points(picture.points, file);
    if (!rc)
    {
        rc = read_lines(picture.lines, file);
        if (rc)
            free_points(picture.points);
    }
    return rc;
}

err_t load_picture(picture_t &picture)
{
    FILE *file = fopen("filename", "r");
    err_t rc = ERR_OK;

    if (!file)
    {
        rc = ERR_FILEOPEN;
    }
    else
    {
        picture_t tmp_picture;
        rc = read_picture(tmp_picture, file);

        fclose(file);

        if (!rc)
        {
            rc = calc_center(tmp_picture.center, tmp_picture.points);
            if (!rc)
            {
                free_picture(picture);
                picture = tmp_picture;
            }
        }
    }
    return rc;
}

err_t undo_picture(picture_t &picture, const last_transform_t &last_transform)
{
    err_t rc = ERR_OK;
    if (last_transform.type == MOVE_PICTURE)
    {
        move_t move;
        move.dx = -last_transform.move.dx;
        move.dy = -last_transform.move.dy;
        rc = move_picture(picture, move);
    }
    else if (last_transform.type == SCALE_PICTURE)
    {
        scale_t scale;
        scale.kx = 1 / last_transform.scale.kx;
        scale.ky = 1 / last_transform.scale.ky;
        rc = scale_picture(picture, scale);
    }
    else if (last_transform.type == ROTATE_PICTURE)
    {
        double angle = -last_transform.rotate_angle;
        rc = rotate_picture(picture, angle);
    }
    return rc;
}

void set_center_picture(picture_t &picture, const point_t &center)
{
    picture.center = center;
}

err_t move_picture(picture_t &picture, const move_t &move)
{
    err_t rc = ERR_OK;
    rc = move_points(picture.points, move);
    if (!rc)
        move_point(picture.center, move);
    return rc;
}

err_t scale_picture(picture_t &picture, const scale_t &scale)
{
    err_t rc = ERR_OK;
    rc = scale_points(picture.points, picture.center, scale);
    return rc;
}

err_t rotate_picture(picture_t &picture, const double angle)
{
    err_t rc = ERR_OK;
    rc = rotate_points(picture.points, picture.center, angle);
    return rc;
}
