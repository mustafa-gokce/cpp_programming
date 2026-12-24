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
