cmake_minimum_required(VERSION 3.10)
project(FiguresLab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем поддиректории
include_directories(include)

# Основная программа
add_executable(figures_main
    src/main.cpp
    src/figure.cpp
    src/trapezoid.cpp
    src/rhombus.cpp
    src/pentagon.cpp
)

# Тесты
add_subdirectory(tests)