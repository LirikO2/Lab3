#include "trapezoid.h"
#include <cmath>
#include <stdexcept>

Trapezoid::Trapezoid() {
    points[0] = Point(0, 0);
    points[1] = Point(1, 0);
    points[2] = Point(0.8, 1);
    points[3] = Point(0.2, 1);
}

Trapezoid::Trapezoid(const Point& p1, const Point& p2, const Point& p3, const Point& p4) {
    points[0] = p1;
    points[1] = p2;
    points[2] = p3;
    points[3] = p4;
}

Trapezoid::Trapezoid(const Trapezoid& other) {
    for (int i = 0; i < 4; ++i) {
        points[i] = other.points[i];
    }
}

Trapezoid::Trapezoid(Trapezoid&& other) noexcept {
    for (int i = 0; i < 4; ++i) {
        points[i] = std::move(other.points[i]);
    }
}

Trapezoid& Trapezoid::operator=(const Trapezoid& other) {
    if (this != &other) {
        for (int i = 0; i < 4; ++i) {
            points[i] = other.points[i];
        }
    }
    return *this;
}

Trapezoid& Trapezoid::operator=(Trapezoid&& other) noexcept {
    if (this != &other) {
        for (int i = 0; i < 4; ++i) {
            points[i] = std::move(other.points[i]);
        }
    }
    return *this;
}

Point Trapezoid::center() const {
    double sum_x = 0, sum_y = 0;
    for (int i = 0; i < 4; ++i) {
        sum_x += points[i].x;
        sum_y += points[i].y;
    }
    return Point(sum_x / 4, sum_y / 4);
}

Trapezoid::operator double() const {
    // (a + b) * h / 2
    double base1 = std::sqrt(std::pow(points[1].x - points[0].x, 2) + 
                            std::pow(points[1].y - points[0].y, 2));
    double base2 = std::sqrt(std::pow(points[2].x - points[3].x, 2) + 
                            std::pow(points[2].y - points[3].y, 2));
    
    // Высота - среднее расстояние между основаниями
    double height = (std::abs(points[0].y - points[3].y) + 
                    std::abs(points[1].y - points[2].y)) / 2;
    
    return (base1 + base2) * height / 2;
}

void Trapezoid::print(std::ostream& os) const {
    os << "Trapezoid: ";
    for (int i = 0; i < 4; ++i) {
        os << "(" << points[i].x << ", " << points[i].y << ")";
        if (i < 3) os << " ";
    }
}

void Trapezoid::read(std::istream& is) {
    for (int i = 0; i < 4; ++i) {
        if (!(is >> points[i].x >> points[i].y)) {
            throw std::runtime_error("Invalid input for trapezoid");
        }
    }
}

bool Trapezoid::operator==(const Figure& other) const {
    const Trapezoid* otherTrapezoid = dynamic_cast<const Trapezoid*>(&other);
    if (!otherTrapezoid) return false;
    
    for (int i = 0; i < 4; ++i) {
        if (!(points[i] == otherTrapezoid->points[i])) {
            return false;
        }
    }
    return true;
}

std::unique_ptr<Figure> Trapezoid::clone() const {
    return std::make_unique<Trapezoid>(*this);
}