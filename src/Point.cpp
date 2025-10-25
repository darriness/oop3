#include "Point.h"
#include <cmath>

Point::Point(double _x, double _y) : x(_x), y(_y) {}

std::ostream& operator<<(std::ostream& os, const Point& p){
    os << "(" << p.x << ", " << p.y << ")";
    return os;
}

std::istream& operator>>(std::istream& is, Point& p){
    is >> p.x >> p.y;
    return is;
}

double distance(const Point& p1, const Point& p2) {
    return std::sqrt(std::pow(p1.x - p2.x, 2) + std::pow(p1.y - p2.y, 2));
}

double collen(const Point& v1, const Point& v2){
    return v1.x * v2.y - v1.y * v2.x;
}

bool Point::operator==(const Point& other) const{
    const double eps = 1e-9;
    return (std::abs(x - other.x) < eps) && (std::abs(y - other.y) < eps);
}
