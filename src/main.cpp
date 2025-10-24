#include <iostream>
#include <memory>
#include "figure_array.h"

void printMenu() {
    std::cout << "\n=== Figure Management System ===" << std::endl;
    std::cout << "1. Add Trapezoid" << std::endl;
    std::cout << "2. Add Rhombus" << std::endl;
    std::cout << "3. Add Pentagon" << std::endl;
    std::cout << "4. Remove Figure" << std::endl;
    std::cout << "5. Print All Figures" << std::endl;
    std::cout << "6. Calculate Total Area" << std::endl;
    std::cout << "7. Exit" << std::endl;
    std::cout << "Choose an option: ";
}

int main() {
    FigureArray figureArray;
    int choice;

    do {
        printMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::cout << "Enter 4 points for trapezoid (x1 y1 x2 y2 x3 y3 x4 y4): ";
                auto trapezoid = std::make_unique<Trapezoid>();
                try {
                    std::cin >> *trapezoid;
                    figureArray.addFigure(std::move(trapezoid));
                    std::cout << "Trapezoid added successfully!" << std::endl;
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << std::endl;
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                }
                break;
            }
            case 2: {
                std::cout << "Enter 4 points for rhombus (x1 y1 x2 y2 x3 y3 x4 y4): ";
                auto rhombus = std::make_unique<Rhombus>();
                try {
                    std::cin >> *rhombus;
                    figureArray.addFigure(std::move(rhombus));
                    std::cout << "Rhombus added successfully!" << std::endl;
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << std::endl;
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                }
                break;
            }
            case 3: {
                std::cout << "Enter 5 points for pentagon (x1 y1 x2 y2 x3 y3 x4 y4 x5 y5): ";
                auto pentagon = std::make_unique<Pentagon>();
                try {
                    std::cin >> *pentagon;
                    figureArray.addFigure(std::move(pentagon));
                    std::cout << "Pentagon added successfully!" << std::endl;
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << std::endl;
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                }
                break;
            }
            case 4: {
                int index;
                std::cout << "Enter index to remove: ";
                std::cin >> index;
                if (index >= 0 && index < figureArray.size()) {
                    figureArray.removeFigure(index);
                    std::cout << "Figure removed successfully!" << std::endl;
                } else {
                    std::cout << "Invalid index!" << std::endl;
                }
                break;
            }
            case 5:
                figureArray.printAll();
                break;
            case 6:
                std::cout << "Total area of all figures: " << figureArray.totalArea() << std::endl;
                break;
            case 7:
                std::cout << "Goodbye!" << std::endl;
                break;
            default:
                std::cout << "Invalid option!" << std::endl;
                break;
        }
    } while (choice != 7);

    return 0;
}