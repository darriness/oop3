#include "Array.h"
#include <iostream>

Array::~Array() {
    for (Figure* fig : figures) {
        delete fig;
    }
}

Array::Array(const Array& other) {
    for (const Figure* fig: other.figures) {
        figures.push_back(fig->clone());
    }
}

Array& Array::operator=(const Array& other){
    if (this == &other) return *this;

    for (Figure* fig: figures) {
        delete fig;
    }
    figures.clear();

    figures.reserve(other.figures.size());
    for (const Figure* fig : other.figures) {
        figures.push_back(fig->clone());
    }
    return *this;
}

Array::Array(Array&& other) noexcept : figures(std::move(other.figures)){
    other.figures.clear();
}

Array& Array::operator=(Array&& other) noexcept {
    if (this == &other) return *this;

    for (Figure* fig : figures) {
        delete fig;
    }

    figures = std::move(other.figures);
    other.figures.clear();

    return *this;
}

void Array::add(Figure* figure) {
    if (figure == nullptr) return;
    figures.push_back(figure);
}

void Array::remove(size_t index) {
    if (index >= figures.size()) {
        throw std::out_of_range("Index out of range");
    }
    delete figures[index];
    figures.erase(figures.begin() + index);
}

double Array::total_area() const {
    double value = 0.0;
    for (const Figure* fig : figures) {
        value += (double)*fig;
    }
    return value;
}

void Array::print_all() const {
    if (figures.empty()) {
        std::cout << "Array of figures is empty" << std::endl;
        return;
    }
    for (size_t i = 0; i < figures.size(); i++) {
        std::cout << "Figure №" << i << std::endl;
        std::cout << "Coordinates: " << *figures[i] << std::endl;
        std::cout << "Center: " << figures[i]->center() << std::endl;
        std::cout << "Square: " << (double)*figures[i] << std::endl;
    }
}


Figure* Array::get(size_t index) const {
    if (index >= figures.size()) {
        throw std::out_of_range("Index out of range");
    }
    return figures[index];
}

