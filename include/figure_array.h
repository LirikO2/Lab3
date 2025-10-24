#ifndef FIGURE_ARRAY_H
#define FIGURE_ARRAY_H

#include <iostream>
#include <vector>
#include <memory>
#include "figure.h"
#include "trapezoid.h"
#include "rhombus.h"
#include "pentagon.h"

class FigureArray {
private:
    std::vector<std::unique_ptr<Figure>> figures;

public:
    void addFigure(std::unique_ptr<Figure> figure) {
        figures.push_back(std::move(figure));
    }

    void removeFigure(int index) {
        if (index >= 0 && index < figures.size()) {
            figures.erase(figures.begin() + index);
        }
    }

    void printAll() const {
        for (size_t i = 0; i < figures.size(); ++i) {
            std::cout << "Figure " << i << ": " << *figures[i] << std::endl;
            std::cout << "Center: (" << figures[i]->center().x << ", " 
                      << figures[i]->center().y << ")" << std::endl;
            std::cout << "Area: " << static_cast<double>(*figures[i]) << std::endl;
            std::cout << std::endl;
        }
    }

    double totalArea() const {
        double total = 0;
        for (const auto& figure : figures) {
            total += static_cast<double>(*figure);
        }
        return total;
    }

    size_t size() const {
        return figures.size();
    }

    // Методы для тестирования
    const std::vector<std::unique_ptr<Figure>>& getFigures() const {
        return figures;
    }
};

#endif