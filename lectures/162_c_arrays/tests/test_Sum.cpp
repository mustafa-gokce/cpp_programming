#include <array>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/Sum.h"

using namespace arrays;

class TestSum
{
public:
    /*
     * Sum test fixture.
     * The three containers hold the same points.
     */
    TestSum()
        : points{4, 5, 6}
        , fixedPoints{4, 5, 6}
        , listPoints{4, 5, 6}
    {}

    // delete copy and move operators
    TestSum(const TestSum &) = delete;
    TestSum &operator=(const TestSum &) = delete;
    TestSum(TestSum &&) = delete;
    TestSum &operator=(TestSum &&) = delete;

protected:
    const int points[Sum::POINT_COUNT];                  // C array
    const std::array<int, Sum::POINT_COUNT> fixedPoints; // array that knows its size
    const std::vector<int> listPoints;                   // list of any size
};

TEST_CASE_METHOD(TestSum, "The count decides how much of a C array is added", "[Sum][testCount]")
{
    REQUIRE(Sum::getSum(points, Sum::POINT_COUNT) == 15);
    REQUIRE(Sum::getSum(points, 2) == 9);
    REQUIRE(Sum::getSum(points, 0) == 0);
}

TEST_CASE_METHOD(TestSum, "A std::array and a std::vector are added whole", "[Sum][testWhole]")
{
    REQUIRE(Sum::getSum(fixedPoints) == 15);
    REQUIRE(Sum::getSum(listPoints) == 15);
}
