cmake_minimum_required(VERSION 3.10)

# Поиск GoogleTest
find_package(GTest REQUIRED)

add_executable(figures_tests
    test_figures.cpp
    ../src/figure.cpp
    ../src/trapezoid.cpp
    ../src/rhombus.cpp
    ../src/pentagon.cpp
)

target_include_directories(figures_tests PRIVATE ../include)
target_link_libraries(figures_tests GTest::gtest GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(figures_tests)