#pragma once
#include "Figure.h"

class Rectangle : public Figure {
    public:
        Rectangle() = default;
        Rectangle(const Point& p1, const Point& p2, const Point& p3, const Point& p4);

        Point center() const override;
        void print(std::ostream& os) const override;
        void read(std::istream& is) override;
        double area() const override;

        Rectangle(const Rectangle& other) = default;
        Figure& operator=(const Figure& other) override;
        Figure& operator=(Figure&& other) override;
        bool operator==(const Figure& other) const override; 
        Figure* clone() const override;

        private:
        //dlina storons
            double side_length(const Point& p1, const Point& p2) const;
            //check correctnost
            void check_vertices(const Point& p1, const Point& p2, const Point& p3, const Point& p4);
};