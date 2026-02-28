#include "error.h"
#include "request.h"
#include "picture.h"
#include "draw.h"

err_t handle_request(request_t request)
{
    static picture_t picture = create_picture();

    err_t rc = ERR_OK;

    switch (request.type) {
    case LOAD:
        rc = load_picture(picture);
        break;
    case MOVE:
        rc = move_picture(picture, request.move);
        break;
    case SCALE:
        rc = scale_picture(picture, request.scale);
        break;
    case ROTATE:
        rc = rotate_picture(picture, request.rotate_angle);
        break;
    case SET_CENTER:
        set_center_picture(picture, request.center);
        break;
    case DRAW:
        rc = draw_picture(picture, request.scene);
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
