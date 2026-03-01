#ifndef REQUEST_H
#define REQUEST_H

#include "transform.h"
#include "point.h"

#include "error.h"


#include <QGraphicsScene>

enum type_request_t
{
    LOAD,
    DRAW,
    MOVE,
    SCALE,
    ROTATE,
    SET_CENTER,
    UNDO,
    EXIT
};

struct request_t
{
    type_request_t type;
    union
    {
        move_t move;
        scale_t scale;
        double rotate_angle;
        point_t center;
        QGraphicsScene *scene;
    };
};

err_t handle_request(request_t request);

#endif // REQUEST_H
