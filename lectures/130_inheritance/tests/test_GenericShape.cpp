#include <memory>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/Circle.h"
#include "../include/Rectangle.h"

class TestGenericShape
{
public:
    /*
     * Generic shape test fixture.
     * It has two rectangles and a circle with known sizes.
     */
    TestGenericShape()
        : rectangle(3.0, 4.0)
        , square(5.0, 5.0)
        , circle(2.0)
    {}

    // delete copy and move operators
    TestGenericShape(const TestGenericShape &) = delete;
    TestGenericShape &operator=(const TestGenericShape &) = delete;
    TestGenericShape(TestGenericShape &&) = delete;
    TestGenericShape &operator=(TestGenericShape &&) = delete;

protected:
    const shapes::Rectangle::Rectangle rectangle; // rectangle with the sides 3 and 4
    const shapes::Rectangle::Rectangle square;    // rectangle with the sides 5 and 5
    const shapes::Circle::Circle circle;          // circle with the radius 2
};

TEST_CASE_METHOD(TestGenericShape,
                 "A base reference gets the rectangle area",
                 "[GenericShape][testRectangle]")
{
    const shapes::GenericShape::GenericShape &first = rectangle;
    const shapes::GenericShape::GenericShape &second = square;
    REQUIRE(first.getArea() == Catch::Approx(12.0));
    REQUIRE(second.getArea() == Catch::Approx(25.0));
}

TEST_CASE_METHOD(TestGenericShape,
                 "A base reference gets the circle area",
                 "[GenericShape][testCircle]")
{
    // the reference knows only the base class
    const shapes::GenericShape::GenericShape &shape = circle;

    // pi has many digits, so a small distance is allowed
    REQUIRE(shape.getArea() == Catch::Approx(12.566).margin(0.001));
}

TEST_CASE_METHOD(TestGenericShape,
                 "The total area adds up the list",
                 "[GenericShape][testTotalArea]")
{
    std::vector<std::unique_ptr<shapes::GenericShape::GenericShape>> allShapes;
    allShapes.push_back(std::make_unique<shapes::Rectangle::Rectangle>(3.0, 4.0));
    allShapes.push_back(std::make_unique<shapes::Rectangle::Rectangle>(2.5, 3.0));
    REQUIRE(shapes::GenericShape::getTotalArea(allShapes) == Catch::Approx(19.5));
}

TEST_CASE_METHOD(TestGenericShape, "Only circles count for the radius", "[GenericShape][testRadius]")
{
    // without a circle there is no radius
    std::vector<std::unique_ptr<shapes::GenericShape::GenericShape>> allShapes;
    allShapes.push_back(std::make_unique<shapes::Rectangle::Rectangle>(9.0, 9.0));
    REQUIRE(shapes::Circle::getLargestRadius(allShapes) == Catch::Approx(0.0));

    // the larger of two circles counts
    allShapes.push_back(std::make_unique<shapes::Circle::Circle>(2.0));
    allShapes.push_back(std::make_unique<shapes::Circle::Circle>(1.0));
    REQUIRE(shapes::Circle::getLargestRadius(allShapes) == Catch::Approx(2.0));
}
