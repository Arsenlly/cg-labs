#include "error.h"
#include "request.h"
#include "picture.h"
#include "draw.h"
#include "transform.h"

err_t handle_request(request_t request)
{
    static picture_t picture = create_picture();
    static last_transform_t last_transform = {NO_TRANSFORM};


    err_t rc = ERR_OK;

    switch (request.type) {
    case LOAD:
        rc = load_picture(picture);
        break;
    case MOVE:
        rc = move_picture(picture, request.move);
        last_transform.type = MOVE_PICTURE;
        last_transform.move = request.move;
        break;
    case SCALE:
        rc = scale_picture(picture, request.scale);
        last_transform.type = SCALE_PICTURE;
        last_transform.scale = request.scale;
        break;
    case ROTATE:
        rc = rotate_picture(picture, request.rotate_angle);
        last_transform.type = ROTATE_PICTURE;
        last_transform.rotate_angle = request.rotate_angle;
        break;
    case SET_CENTER:
        set_center_picture(picture, request.center);
        break;
    case DRAW:
        rc = draw_picture(picture, request.scene);
        break;
    case UNDO:
        if (last_transform.type != NO_TRANSFORM)
            rc = undo_picture(picture, last_transform);
        last_transform.type = NO_TRANSFORM;
        break;
    case EXIT:
        free_picture(picture);
        break;
    default:
        rc = ERR_UNKNOWN_TYPE_REQ;
        break;
    }

    return rc;
}
