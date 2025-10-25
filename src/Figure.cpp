#include "Figure.h"

std::ostream& operator<<(std::ostream& os, const Figure& figure) {
    figure.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, Figure& figure) {
    figure.read(is);
    return is;
}

Figure& Figure::operator=(const Figure& other) {
    if (this == &other) return *this;
    vertices = other.vertices;
    return *this;
}

Figure& Figure::operator=(Figure&& other){
    if (this != &other) {
        vertices = std::move(other.vertices);
        other.vertices.clear();
    }
    return *this;
}
