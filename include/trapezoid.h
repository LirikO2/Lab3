#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "figure.h"

class Trapezoid : public Figure {
private:
    Point points[4]; // Вершины трапеции
    
public:
    Trapezoid();
    Trapezoid(const Point& p1, const Point& p2, const Point& p3, const Point& p4);
    
    // Копирующий конструктор
    Trapezoid(const Trapezoid& other);
    
    // Перемещающий конструктор
    Trapezoid(Trapezoid&& other) noexcept;
    
    // Оператор присваивания копированием
    Trapezoid& operator=(const Trapezoid& other);
    
    // Оператор присваивания перемещением
    Trapezoid& operator=(Trapezoid&& other) noexcept;
    
    // Реализация виртуальных методов
    Point center() const override;
    explicit operator double() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool operator==(const Figure& other) const override;
    std::unique_ptr<Figure> clone() const override;
    
    // Геттеры для тестирования
    const Point* getPoints() const { return points; }
};

#endif