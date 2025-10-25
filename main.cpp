#include "Array.h"
#include "Rectangle.h"
#include "Rhombus.h"
#include "Point.h"
#include "Trapezoid.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

int main() {
    Array figures_array;
    try{
        std::cout << "Демонстрация лабораторной работы" << std::endl;
        std::cout << "Addition with constructions" << std::endl;

        Figure* rect = new Rectangle(Point(0, 0), Point(4, 0), Point(4, 3), Point(0, 3));
        figures_array.add(rect);

        Figure* rhombus = new Rhombus (Point(0, 2), Point(2, 0), Point(0, -2), Point(-2, 0));
        figures_array.add(rhombus);

        Figure* trap1 = new Trapezoid(Point(0, 0), Point(6, 0), Point(4, 3), Point(2, 3));
        figures_array.add(trap1);

        Figure* trap2 = new Trapezoid(Point(0, 0), Point(6, 0), Point(4, 3), Point(2, 3));
        figures_array.add(trap2);

        // пергруз
        Figure* fig = new Rectangle();
        std::cin >> *fig;
        figures_array.add(fig);

        figures_array.print_all();

        // square
        double total = figures_array.total_area();
        std::cout << "square: " << std::fixed << std::setprecision(2) << total << std::endl;

        Figure* f0 = figures_array.get(0);
        Figure* f2 = figures_array.get(2);
        Figure* f3 = figures_array.get(3);

        std::cout << "Sravnenie f2 and f3" << (*f2 == *f3) << std::endl;
        std::cout << "Sravnenie f0 and f2" << (*f2 == *f0) << std::endl;

        Figure* f_copy = f0->clone();
        std::cout << "Original: " << *f0 << std::endl;
        std::cout << "Clone :" << *f_copy << std::endl;

        Array array_b = std::move(figures_array);
        array_b.print_all();
        figures_array = std::move(array_b);

        size_t index_remove = 0;
        figures_array.remove(index_remove);

        std::cout << std::fixed << std::setprecision(2) << figures_array.total_area() << std::endl;

        figures_array.print_all();
    }catch (const std::exception& error) {
        std::cerr << "Catched exception" << error.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "unknown exception" << std::endl;
        return 1;
    }

    return 0;
}