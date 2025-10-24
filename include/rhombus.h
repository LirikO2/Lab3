#ifndef RHOMBUS_H
#define RHOMBUS_H

#include "figure.h"

class Rhombus : public Figure {
private:
    Point points[4]; // Вершины ромба
    
public:
    Rhombus();
    Rhombus(const Point& center, double diagonal1, double diagonal2);
    
    // Конструкторы и операторы
    Rhombus(const Rhombus& other);
    Rhombus(Rhombus&& other) noexcept;
    Rhombus& operator=(const Rhombus& other);
    Rhombus& operator=(Rhombus&& other) noexcept;
    
    // Виртуальные методы
    Point center() const override;
    explicit operator double() const override;
    void print(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool operator==(const Figure& other) const override;
    std::unique_ptr<Figure> clone() const override;
    
    const Point* getPoints() const { return points; }
};

#endif