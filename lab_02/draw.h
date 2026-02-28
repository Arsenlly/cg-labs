#ifndef DRAW_H
#define DRAW_H

#include "error.h"
#include "picture.h"

#include <QGraphicsScene>

err_t draw_picture(const picture_t &picture, QGraphicsScene *scene);

#endif // DRAW_H
