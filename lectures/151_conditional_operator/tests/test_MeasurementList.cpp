#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/MeasurementList.h"

class TestMeasurementList
{
public:
    /*
     * Measurement list test fixture.
     * It has three values of the humidity, one of them is small.
     */
    TestMeasurementList()
        : values{40, 3, 50}
    {}

    // delete copy and move operators
    TestMeasurementList(const TestMeasurementList &) = delete;
    TestMeasurementList &operator=(const TestMeasurementList &) = delete;
    TestMeasurementList(TestMeasurementList &&) = delete;
    TestMeasurementList &operator=(TestMeasurementList &&) = delete;

protected:
    const std::vector<int> values; // humidity in percent
};

TEST_CASE_METHOD(TestMeasurementList,
                 "The mean leaves out the values below the minimum",
                 "[MeasurementList][testMean]")
{
    // 3 is below 10, a value equal to the minimum counts, and no value reaches 90
    REQUIRE(measurements::MeasurementList::getMean(values, 10) == Catch::Approx(45.0));
    REQUIRE(measurements::MeasurementList::getMean(values, 3) == Catch::Approx(31.0));
    REQUIRE(measurements::MeasurementList::getMean(values, 90) == Catch::Approx(0.0));
}

TEST_CASE_METHOD(TestMeasurementList,
                 "The word after the number fits one value and many values",
                 "[MeasurementList][testText]")
{
    REQUIRE(measurements::MeasurementList::getCountText(0) == "0 values");
    REQUIRE(measurements::MeasurementList::getCountText(1) == "1 value");
    REQUIRE(measurements::MeasurementList::getCountText(3) == "3 values");
}
