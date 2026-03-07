#ifndef TRANSFORM_H
#define TRANSFORM_H

enum type_transform_t
{
    SCALE_PICTURE,
    ROTATE_PICTURE,
    MOVE_PICTURE,
    NO_TRANSFORM
};

struct move_t
{
    double dx;
    double dy;
};

struct scale_t
{
    double kx;
    double ky;
};

struct last_transform_t
{
    type_transform_t type;
    union
    {
        move_t move;
        scale_t scale;
        double rotate_angle;
    };
};

#endif // TRANSFORM_H
