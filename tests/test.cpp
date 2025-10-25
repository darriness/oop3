#include "gtest/gtest.h"
#include "Rectangle.h"
#include "Rhombus.h"
#include "Trapezoid.h"
#include "Array.h"
#include <cmath>
#include <iostream>

// --- Вспомогательные функции для тестирования ---

// Макрос для сравнения double с учетом погрешности
const double EPSILON = 1e-9;
#define IS_EQUAL(a, b) (std::abs((a) - (b)) < EPSILON)

// --- Тестирование отдельных фигур (Площадь и Центр) ---

// Проверка Прямоугольника
TEST(FigureTest, RectangleAreaAndCenter) {
    // Прямоугольник: (0,0), (4,0), (4,3), (0,3). Ожидаемая Площадь = 12.0, Центр = (2.0, 1.5)
    Rectangle rect(Point(0, 0), Point(4, 0), Point(4, 3), Point(0, 3));
    
    // 1. Площадь (Оператор приведения к double)
    ASSERT_TRUE(IS_EQUAL((double)rect, 12.0)) << "Rectangle Area calculation failed.";
    
    // 2. Центр
    Point expected_center(2.0, 1.5);
    ASSERT_TRUE(rect.center() == expected_center) << "Rectangle Center calculation failed. Got: " << rect.center();
}

// Проверка Ромба
TEST(FigureTest, RhombusAreaAndCenter) {
    // Ромб: (0, 2), (2, 0), (0, -2), (-2, 0). Ожидаемая Площадь = 8.0 (d1=4, d2=4), Центр = (0, 0)
    Rhombus rhombus(Point(0, 2), Point(2, 0), Point(0, -2), Point(-2, 0));
    
    // 1. Площадь
    ASSERT_TRUE(IS_EQUAL((double)rhombus, 8.0)) << "Rhombus Area calculation failed.";
    
    // 2. Центр
    Point expected_center(0.0, 0.0);
    ASSERT_TRUE(rhombus.center() == expected_center) << "Rhombus Center calculation failed. Got: " << rhombus.center();
}

// Проверка Трапеции
TEST(FigureTest, TrapezoidAreaAndCenter) {
    // Трапеция: (0,0), (6,0), (4,3), (2,3). Основания: 6 и 2. Высота: 3. Ожидаемая Площадь = 12.0, Центр (сложнее, но проверим)
    Trapezoid trap(Point(0, 0), Point(6, 0), Point(4, 3), Point(2, 3));
    
    // 1. Площадь
    ASSERT_TRUE(IS_EQUAL((double)trap, 12.0)) << "Trapezoid Area calculation failed.";
    
    // 2. Центр (Ожидаемый центр: (3.0, 1.0) для этой симметричной трапеции)
    // x_c = ((b1+2b2)*h + (2b1+b2)*h)/ (3*(b1+b2)) 
    // Центр для этой трапеции: x = 3.0, y = 1.0
    Point expected_center(3.0, 1.5);
    ASSERT_TRUE(trap.center() == expected_center) << "Trapezoid Center calculation failed. Got: " << trap.center();
}

// --- Тестирование полиморфизма и класса Array ---

// Тестирование общей площади и полиморфизма
TEST(ArrayTest, TotalAreaPolymorphism) {
    Array arr;
    
    // Фигура 1: Rectangle (Area 12.0)
    arr.add(new Rectangle(Point(0, 0), Point(4, 0), Point(4, 3), Point(0, 3)));
    
    // Фигура 2: Rhombus (Area 8.0)
    arr.add(new Rhombus(Point(0, 2), Point(2, 0), Point(0, -2), Point(-2, 0)));
    
    // Фигура 3: Trapezoid (Area 12.0)
    arr.add(new Trapezoid(Point(0, 0), Point(6, 0), Point(4, 3), Point(2, 3)));
    
    // Ожидаемая общая площадь: 12.0 + 8.0 + 12.0 = 32.0
    ASSERT_TRUE(IS_EQUAL(arr.total_area(), 32.0)) << "Total area calculation failed.";
}

// Тестирование операции сравнения (==)
TEST(ArrayTest, ComparisonOperator) {
    // Фигуры 1 и 2 должны быть равны
    Figure* rect1 = new Rectangle(Point(0, 0), Point(1, 0), Point(1, 1), Point(0, 1));
    Figure* rect2 = new Rectangle(Point(0, 0), Point(1, 0), Point(1, 1), Point(0, 1));
    
    // Фигура 3 должна быть НЕ равна
    Figure* rect3 = new Rectangle(Point(0, 0), Point(2, 0), Point(2, 1), Point(0, 1));
    
    // Фигура 4 другого типа
    Figure* rhombus = new Rhombus(Point(0, 1), Point(1, 0), Point(0, -1), Point(-1, 0));

    // Сравнение равных объектов
    ASSERT_TRUE(*rect1 == *rect2) << "Comparison of identical figures failed.";

    // Сравнение не равных объектов одного типа
    ASSERT_FALSE(*rect1 == *rect3) << "Comparison of different figures failed.";

    // Сравнение объектов разных типов
    ASSERT_FALSE(*rect1 == *rhombus) << "Comparison of different types failed.";

    delete rect1;
    delete rect2;
    delete rect3;
    delete rhombus;
}

// Тестирование глубокого копирования и перемещения
TEST(ArrayTest, CopyAndMoveSemantics) {
    Array arr_A;
    arr_A.add(new Rectangle(Point(0, 0), Point(1, 0), Point(1, 1), Point(0, 1))); // Area 1.0
    
    // 1. Тест на конструктор копирования (Глубокое копирование)
    Array arr_B = arr_A; 
    
    // 2. Удаляем фигуру из оригинала (arr_A)
    arr_A.remove(0); 
    
    // Проверка: arr_B должна сохранить свою фигуру
    ASSERT_TRUE(IS_EQUAL(arr_A.total_area(), 0.0)) << "Original array A was not cleared.";
    ASSERT_TRUE(IS_EQUAL(arr_B.total_area(), 1.0)) << "Copy B did not perform deep copy.";

    // 3. Тест на конструктор перемещения
    Array arr_C = std::move(arr_B); // Перемещаем из B в C

    // Проверка: B должен быть пуст, C должен содержать ресурсы
    ASSERT_TRUE(IS_EQUAL(arr_B.total_area(), 0.0)) << "Source array B was not moved-from correctly.";
    ASSERT_TRUE(IS_EQUAL(arr_C.total_area(), 1.0)) << "Destination array C did not receive resources.";
}

// Тестирование удаления
TEST(ArrayTest, RemoveFunctionality) {
    Array arr;
    arr.add(new Rectangle(Point(0, 0), Point(1, 0), Point(1, 1), Point(0, 1))); // Area 1.0 (Index 0)
    arr.add(new Rhombus(Point(0, 2), Point(2, 0), Point(0, -2), Point(-2, 0))); // Area 8.0 (Index 1)
    
    ASSERT_TRUE(IS_EQUAL(arr.total_area(), 9.0)) << "Initial total area is wrong.";

    // Удаляем фигуру по индексу 0
    arr.remove(0); 
    
    // Проверка: общая площадь должна быть 8.0
    ASSERT_TRUE(IS_EQUAL(arr.total_area(), 8.0)) << "Area after removal failed.";
    
    // Проверка: удаление по неверному индексу должно бросить исключение
    ASSERT_THROW(arr.remove(5), std::out_of_range) << "Out of bounds removal did not throw exception.";
}