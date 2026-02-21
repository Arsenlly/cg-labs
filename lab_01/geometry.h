#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <cmath>
#include <vector>

#include "points.h"

#define PI 3.14159

struct Circle
{
    Point center;
    double radius;
};

bool search_circle(PointsStorage *points, Circle *circle);

#endif // GEOMETRY_H
