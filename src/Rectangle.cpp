#include "Rectangle.h"
// #include <algorithm>
#include <stdexcept>

Rectangle::Rectangle(const Point& p1, const Point& p2, const Point& p3, const Point& p4) {
    // check 
    vertices.push_back(p1);
    vertices.push_back(p2);
    vertices.push_back(p3);
    vertices.push_back(p4);
}

double Rectangle::side_length(const Point& p1, const Point& p2) const {
    return std::sqrt(std::pow(p1.x - p2.x, 2) + std::pow(p1.y - p2.y, 2));
}

double Rectangle::area() const {
    if (vertices.size() != 4) return 0.0;
    double value = 0.0;
    for (size_t i = 0; i < 4; i++) {
        value += (vertices[i].x * vertices[(i + 1) % 4].y - vertices[(i + 1) % 4].x * vertices[i].y);
    }
    return std::abs(value) / 2.0;
}

Point Rectangle::center() const {
    double sum_x = 0.0;
    double sum_y = 0.0;
    for (const auto& p:vertices) {
        sum_x += p.x;
        sum_y += p.y;
    }
    return Point(sum_x / vertices.size(), sum_y / vertices.size());
}

void Rectangle::print(std::ostream& os) const {
    os << "Rectangle: ";
    for (const auto& p : vertices) {
        os << p << " ";
    }
}

void Rectangle::read(std::istream& is){
    vertices.resize(4);
    for (int i = 0; i < 4; i++) {
        if (!(is >> vertices[i])) throw std::runtime_error("Invalid input");
    }
}

Figure& Rectangle::operator=(const Figure& other) {
    if (this == &other) return *this;
    const Rectangle* rect = dynamic_cast<const Rectangle*> (&other);
    if (!rect) throw std::invalid_argument("ops, what hapenned");
    vertices = rect->vertices;
    return *this;
}

Figure& Rectangle::operator=(Figure&& other) {
    if (this == &other) return *this;
    Rectangle* rect = dynamic_cast<Rectangle*>(&other);
    if (!rect) throw std::invalid_argument("cant move");
    vertices = std::move(rect->vertices);
    return *this;
}

bool Rectangle::operator==(const Figure& other) const {
    const Rectangle* rect = dynamic_cast<const Rectangle*>(&other);
    if (!rect) return false;
    return vertices.size() == rect->vertices.size() && std::equal(vertices.begin(), vertices.end(), rect->vertices.begin());
}

Figure* Rectangle::clone() const {
    return new Rectangle(*this);
}





