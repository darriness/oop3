#pragma once
#include "Point.h"
#include <vector>
#include <cmath>

class Figure {
    public:
        //construction
        Figure() = default;
        // de construction
        virtual ~Figure() = default;

        virtual Point center() const = 0;

        virtual void print(std::ostream& os) const = 0;

        virtual void read(std::istream& is) = 0;

        virtual double area() const = 0;

        explicit operator double() const {return area();}

        friend std::ostream& operator<<(std::ostream& os, const Figure& figure);
        friend std::istream& operator>>(std::istream& is, Figure& figure);

        virtual Figure& operator=(const Figure& other) = 0;
        virtual Figure& operator=(Figure&& other) = 0;
        virtual bool operator==(const Figure& other) const = 0;

        Figure(const Figure& other) = default;
        Figure(Figure&& other) noexcept = default;

        virtual Figure* clone() const = 0;

    protected:
        std::vector<Point> vertices;    
};