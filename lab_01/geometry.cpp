#include "geometry.h"

double calc_circle_area(double radius)
{
    return PI * pow(radius, 2);
}

bool areCollinear(Point p1, Point p2, Point p3)
{
    double area = p1.x*(p2.y - p3.y) + p2.x*(p3.y - p1.y) + p3.x*(p1.y - p2.y);
    return fabs(area) <= 1e-10;
}

double calc_distance(Point p1, Point p2)
{
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

Point calc_center(Point p1, Point p2, Point p3)
{
    Point center;
    double det = (p1.x - p2.x) * (p3.y - p1.y) - (p3.x - p1.x) * (p1.y - p2.y);
    double s_12 = (pow(p1.x, 2) - pow(p2.x, 2) + pow(p1.y, 2) - pow(p2.y, 2)) / 2;
    double s_31 = (pow(p3.x, 2) - pow(p1.x, 2) + pow(p3.y, 2) - pow(p1.y, 2)) / 2;
    center.x = (s_12 * (p3.y - p1.y) - (p1.y - p2.y) * s_31) / det;
    center.y = (s_31 * (p1.x - p2.x) - (p3.x - p1.x) * s_12) / det;
    return center;
}

int count_inside_points(Circle circle, std::vector<Point> *points)
{
    int count = 0;
    int n_pt = points->size();
    for (int i = 0;i < n_pt;i++)
    {
        if (calc_distance(circle.center, (*points)[i]) - circle.radius <= 1e-10)
            count++;
    }
    return count;
}

bool search_circle(PointsStorage *points, Circle *circle)
{
    int n_set1 = points->firstPointsSet.size();
    int n_inpt = ceil(0.8 * points->secondPointsSet.size());
    Circle buf_circle;
    Circle res_circle;
    double cur_area;

    bool found = false;

    for (int i = 0;i < n_set1;i++)
    {
        for (int j = i + 1;j < n_set1;j++)
        {
            for (int k = j + 1;k < n_set1;k++)
            {
                if (!areCollinear(points->firstPointsSet[i], points->firstPointsSet[j], points->firstPointsSet[k]))
                {
                    buf_circle.center = calc_center(points->firstPointsSet[i], points->firstPointsSet[j], points->firstPointsSet[k]);
                    buf_circle.radius = calc_distance(buf_circle.center, points->firstPointsSet[i]);
                    if (count_inside_points(buf_circle, &points->secondPointsSet) >= n_inpt)
                    {
                        if (!found)
                        {
                            res_circle = buf_circle;
                            cur_area = calc_circle_area(buf_circle.radius);
                            found = true;
                        }
                        else if (calc_circle_area(buf_circle.radius) < cur_area)
                        {
                            res_circle = buf_circle;
                            cur_area = calc_circle_area(buf_circle.radius);
                        }
                    }

                }
            }
        }
    }

    *circle = res_circle;
    return found;
}
