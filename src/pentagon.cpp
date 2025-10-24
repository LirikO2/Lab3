#include "pentagon.h"
#include <cmath>
#include <stdexcept>

Pentagon::Pentagon() {
    // Создаем правильный пятиугольник
    double angle = 2 * M_PI / 5;
    for (int i = 0; i < 5; ++i) {
        points[i] = Point(std::cos(i * angle), std::sin(i * angle));
    }
}

Pentagon::Pentagon(const Point& center, double radius) {
    double angle = 2 * M_PI / 5;
    for (int i = 0; i < 5; ++i) {
        points[i] = Point(center.x + radius * std::cos(i * angle),
                         center.y + radius * std::sin(i * angle));
    }
}

Pentagon::Pentagon(const Pentagon& other) {
    for (int i = 0; i < 5; ++i) {
        points[i] = other.points[i];
    }
}

Pentagon::Pentagon(Pentagon&& other) noexcept {
    for (int i = 0; i < 5; ++i) {
        points[i] = std::move(other.points[i]);
    }
}

Pentagon& Pentagon::operator=(const Pentagon& other) {
    if (this != &other) {
        for (int i = 0; i < 5; ++i) {
            points[i] = other.points[i];
        }
    }
    return *this;
}

Pentagon& Pentagon::operator=(Pentagon&& other) noexcept {
    if (this != &other) {
        for (int i = 0; i < 5; ++i) {
            points[i] = std::move(other.points[i]);
        }
    }
    return *this;
}

Point Pentagon::center() const {
    double sum_x = 0, sum_y = 0;
    for (int i = 0; i < 5; ++i) {
        sum_x += points[i].x;
        sum_y += points[i].y;
    }
    return Point(sum_x / 5, sum_y / 5);
}

Pentagon::operator double() const {
    // Площадь правильного пятиугольника: (5/2) * R^2 * sin(72°)
    double side = std::sqrt(std::pow(points[1].x - points[0].x, 2) + 
                           std::pow(points[1].y - points[0].y, 2));
    return (5.0 / 2.0) * side * side * std::sin(2 * M_PI / 5);
}

void Pentagon::print(std::ostream& os) const {
    os << "Pentagon: ";
    for (int i = 0; i < 5; ++i) {
        os << "(" << points[i].x << ", " << points[i].y << ")";
        if (i < 4) os << " ";
    }
}

void Pentagon::read(std::istream& is) {
    for (int i = 0; i < 5; ++i) {
        if (!(is >> points[i].x >> points[i].y)) {
            throw std::runtime_error("Invalid input for pentagon");
        }
    }
}

bool Pentagon::operator==(const Figure& other) const {
    const Pentagon* otherPentagon = dynamic_cast<const Pentagon*>(&other);
    if (!otherPentagon) return false;
    
    for (int i = 0; i < 5; ++i) {
        if (!(points[i] == otherPentagon->points[i])) {
            return false;
        }
    }
    return true;
}

std::unique_ptr<Figure> Pentagon::clone() const {
    return std::make_unique<Pentagon>(*this);
}