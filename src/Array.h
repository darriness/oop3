#pragma once
#include <Figure.h>
#include <vector>
#include <memory>
#include <algorithm>
#include <stdexcept>

class Array {
    public:
        Array() = default;
        ~Array();

        Array(const Array& other);
        Array(Array&& other) noexcept;

        Array& operator=(const Array& other);
        Array& operator=(Array&& other) noexcept;

        void add(Figure* figure);
        void remove(size_t index);
        double total_area() const;

        void print_all() const;
        Figure* get(size_t index) const;

    private:
        std::vector<Figure*> figures;
};