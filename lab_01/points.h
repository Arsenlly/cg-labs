#ifndef POINTS_H
#define POINTS_H

#include <vector>

struct Point {
    double x;
    double y;
};

struct PointsStorage {
    std::vector<Point> firstPointsSet;
    std::vector<Point> secondPointsSet;
};

void add_point_1_set(PointsStorage *points, double x, double y);
void add_point_2_set(PointsStorage *points, double x, double y);


#endif // POINTS_H
