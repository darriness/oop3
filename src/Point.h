#pragma once
#include <iostream>

struct Point{
    double x = 0.0;
    double y = 0.0;

    Point() = default;
    Point(double _x, double _y);

    double distance(const Point& p1, const Point& p2);
    double collen(const Point& v1, const Point& v2);

    friend std::ostream& operator<<(std::ostream& os, const Point& p);
    friend std::istream& operator>>(std::istream& os, Point& p);

    bool operator==(const Point& other) const;
//bool?
};