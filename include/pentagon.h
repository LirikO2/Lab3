#ifndef PENTAGON_H
#define PENTAGON_H

#include "figure.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class Pentagon : public Figure {
private:
    Point points[5]; // Вершины пятиугольника
    
public:
    Pentagon();
    Pentagon(const Point& center, double radius);
    
    // Конструкторы и операторы
    Pentagon(const Pentagon& other);
    Pentagon(Pentagon&& other) noexcept;
    Pentagon& operator=(const Pentagon& other);
    Pentagon& operator=(Pentagon&& other) noexcept;
    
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