#include "rhombus.h"
#include <cmath>
#include <stdexcept>

Rhombus::Rhombus() {
    points[0] = Point(0, 1);
    points[1] = Point(1, 0);
    points[2] = Point(0, -1);
    points[3] = Point(-1, 0);
}

Rhombus::Rhombus(const Point& center, double diagonal1, double diagonal2) {
    points[0] = Point(center.x, center.y + diagonal1 / 2);
    points[1] = Point(center.x + diagonal2 / 2, center.y);
    points[2] = Point(center.x, center.y - diagonal1 / 2);
    points[3] = Point(center.x - diagonal2 / 2, center.y);
}

Rhombus::Rhombus(const Rhombus& other) {
    for (int i = 0; i < 4; ++i) {
        points[i] = other.points[i];
    }
}

Rhombus::Rhombus(Rhombus&& other) noexcept {
    for (int i = 0; i < 4; ++i) {
        points[i] = std::move(other.points[i]);
    }
}

Rhombus& Rhombus::operator=(const Rhombus& other) {
    if (this != &other) {
        for (int i = 0; i < 4; ++i) {
            points[i] = other.points[i];
        }
    }
    return *this;
}

Rhombus& Rhombus::operator=(Rhombus&& other) noexcept {
    if (this != &other) {
        for (int i = 0; i < 4; ++i) {
            points[i] = std::move(other.points[i]);
        }
    }
    return *this;
}

Point Rhombus::center() const {
    double sum_x = 0, sum_y = 0;
    for (int i = 0; i < 4; ++i) {
        sum_x += points[i].x;
        sum_y += points[i].y;
    }
    return Point(sum_x / 4, sum_y / 4);
}

Rhombus::operator double() const {
    // Площадь ромба: (d1 * d2) / 2
    double d1 = std::sqrt(std::pow(points[2].x - points[0].x, 2) + 
                         std::pow(points[2].y - points[0].y, 2));
    double d2 = std::sqrt(std::pow(points[1].x - points[3].x, 2) + 
                         std::pow(points[1].y - points[3].y, 2));
    return (d1 * d2) / 2;
}

void Rhombus::print(std::ostream& os) const {
    os << "Rhombus: ";
    for (int i = 0; i < 4; ++i) {
        os << "(" << points[i].x << ", " << points[i].y << ")";
        if (i < 3) os << " ";
    }
}

void Rhombus::read(std::istream& is) {
    for (int i = 0; i < 4; ++i) {
        if (!(is >> points[i].x >> points[i].y)) {
            throw std::runtime_error("Invalid input for rhombus");
        }
    }
}

bool Rhombus::operator==(const Figure& other) const {
    const Rhombus* otherRhombus = dynamic_cast<const Rhombus*>(&other);
    if (!otherRhombus) return false;
    
    for (int i = 0; i < 4; ++i) {
        if (!(points[i] == otherRhombus->points[i])) {
            return false;
        }
    }
    return true;
}

std::unique_ptr<Figure> Rhombus::clone() const {
    return std::make_unique<Rhombus>(*this);
}