#include "points.h"

void add_point_1_set(PointsStorage *points, double x, double y)
{
    Point point;
    point.x = x;
    point.y = y;

    points->firstPointsSet.push_back(point);
}

void add_point_2_set(PointsStorage *points, double x, double y)
{
    Point point;
    point.x = x;
    point.y = y;

    points->secondPointsSet.push_back(point);
}
