#include <gtest/gtest.h>
#include "figure.h"
#include "trapezoid.h"
#include "rhombus.h"
#include "pentagon.h"
#include "figure_array.h"

TEST(PointTest, Equality) {
    Point p1(1.0, 2.0);
    Point p2(1.0, 2.0);
    Point p3(3.0, 4.0);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(TrapezoidTest, DefaultConstructor) {
    Trapezoid t;
    auto center = t.center();
    EXPECT_NEAR(center.x, 0.5, 1e-10);
    EXPECT_NEAR(center.y, 0.5, 1e-10);
}

TEST(TrapezoidTest, AreaCalculation) {
    Trapezoid t(Point(0, 0), Point(4, 0), Point(3, 2), Point(1, 2));
    double area = static_cast<double>(t);
    EXPECT_GT(area, 0);
}

TEST(TrapezoidTest, CopyConstructor) {
    Trapezoid t1(Point(0, 0), Point(4, 0), Point(3, 2), Point(1, 2));
    Trapezoid t2(t1);
    EXPECT_TRUE(t1 == t2);
}

TEST(RhombusTest, DefaultConstructor) {
    Rhombus r;
    auto center = r.center();
    EXPECT_NEAR(center.x, 0.0, 1e-10);
    EXPECT_NEAR(center.y, 0.0, 1e-10);
}

TEST(RhombusTest, AreaCalculation) {
    Rhombus r(Point(0, 0), 4.0, 6.0);
    double area = static_cast<double>(r);
    EXPECT_NEAR(area, 12.0, 1e-10);
}

TEST(RhombusTest, Equality) {
    Rhombus r1(Point(0, 0), 4.0, 6.0);
    Rhombus r2(Point(0, 0), 4.0, 6.0);
    EXPECT_TRUE(r1 == r2);
}

TEST(PentagonTest, DefaultConstructor) {
    Pentagon p;
    auto center = p.center();
    EXPECT_NEAR(center.x, 0.0, 1e-10);
    EXPECT_NEAR(center.y, 0.0, 1e-10);
}

TEST(PentagonTest, AreaCalculation) {
    Pentagon p(Point(0, 0), 1.0);
    double area = static_cast<double>(p);
    EXPECT_GT(area, 0);
}

TEST(PentagonTest, CopyAssignment) {
    Pentagon p1(Point(0, 0), 1.0);
    Pentagon p2;
    p2 = p1;
    EXPECT_TRUE(p1 == p2);
}

TEST(FigureArrayTest, AddAndRemoveFigures) {
    FigureArray array;
    EXPECT_EQ(array.size(), 0);
    
    array.addFigure(std::make_unique<Trapezoid>());
    EXPECT_EQ(array.size(), 1);
    
    array.addFigure(std::make_unique<Rhombus>());
    EXPECT_EQ(array.size(), 2);
    
    array.removeFigure(0);
    EXPECT_EQ(array.size(), 1);
}

TEST(FigureArrayTest, TotalArea) {
    FigureArray array;
    array.addFigure(std::make_unique<Trapezoid>());
    array.addFigure(std::make_unique<Rhombus>());
    
    double total = array.totalArea();
    EXPECT_GT(total, 0);
}

TEST(FigureArrayTest, EmptyArray) {
    FigureArray array;
    EXPECT_EQ(array.size(), 0);
    EXPECT_EQ(array.totalArea(), 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}