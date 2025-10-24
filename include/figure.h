#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>
#include <vector>
#include <memory>

class Point {
public:
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}
    
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class Figure {
public:
    virtual ~Figure() = default;
    
    // Вычисление геометрического центра
    virtual Point center() const = 0;
    
    // Вычисление площади
    virtual explicit operator double() const = 0;
    
    // Вывод координат вершин
    virtual void print(std::ostream& os) const = 0;
    
    // Чтение фигуры
    virtual void read(std::istream& is) = 0;
    
    // Операторы сравнения
    virtual bool operator==(const Figure& other) const = 0;
    
    // Виртуальное клонирование
    virtual std::unique_ptr<Figure> clone() const = 0;
};

// Перегрузка операторов ввода/вывода
std::ostream& operator<<(std::ostream& os, const Figure& figure);
std::istream& operator>>(std::istream& is, Figure& figure);

#endif