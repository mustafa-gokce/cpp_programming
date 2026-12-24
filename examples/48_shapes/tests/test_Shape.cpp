#include <memory>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/Circle.h"
#include "../include/Rectangle.h"

// shapes with known sizes
class TestShape
{
public:
    TestShape()
        : rectangle(3.0, 4.0)
        , square(5.0, 5.0)
        , circle(2.0)
    {}

public:
    shapes::Rectangle rectangle; // sides 3 and 4
    shapes::Rectangle square;    // sides 5 and 5
    shapes::Circle circle;       // radius 2
};

TEST_CASE_METHOD(TestShape, "A base reference gets the rectangle area", "[Shape][testRectangle]")
{
    const shapes::Shape &first = rectangle;
    const shapes::Shape &second = square;

    REQUIRE(first.getArea() == Catch::Approx(12.0));
    REQUIRE(second.getArea() == Catch::Approx(25.0));
}

TEST_CASE_METHOD(TestShape, "A base reference gets the circle area", "[Shape][testCircle]")
{
    const shapes::Shape &shape = circle;

    // pi has many digits, so the test only gives two limits
    REQUIRE(shape.getArea() > 12.56);
    REQUIRE(shape.getArea() < 12.57);
}

TEST_CASE_METHOD(TestShape, "The total area adds up the list", "[Shape][testTotalArea]")
{
    std::vector<std::unique_ptr<shapes::Shape>> allShapes;
    allShapes.push_back(std::make_unique<shapes::Rectangle>(3.0, 4.0));
    allShapes.push_back(std::make_unique<shapes::Rectangle>(5.0, 5.0));

    REQUIRE(shapes::getTotalArea(allShapes) == Catch::Approx(37.0));
}
