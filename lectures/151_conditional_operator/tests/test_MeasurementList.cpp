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
    std::vector<int> values; // humidity in percent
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

TEST_CASE_METHOD(TestMeasurementList,
                 "Values below the minimum are removed from the list",
                 "[MeasurementList][testRemove]")
{
    // only the value 3 is below the minimum
    measurements::MeasurementList::removeBelow(values, 10);
    REQUIRE(values == std::vector<int>{40, 50});

    // a value equal to the minimum stays, and an empty list is no problem
    measurements::MeasurementList::removeBelow(values, 50);
    REQUIRE(values == std::vector<int>{50});
    measurements::MeasurementList::removeBelow(values, 51);
    measurements::MeasurementList::removeBelow(values, 51);
    REQUIRE(values.empty());
}

TEST_CASE_METHOD(TestMeasurementList,
                 "Each value is brought into the range from 0 to 100",
                 "[MeasurementList][testLimit]")
{
    values.push_back(104);
    values.push_back(-2);
    measurements::MeasurementList::limitToPercent(values);
    REQUIRE(values == std::vector<int>{40, 3, 50, 100, 0});
}

TEST_CASE_METHOD(TestMeasurementList,
                 "The spread is the largest value minus the smallest",
                 "[MeasurementList][testSpread]")
{
    // the largest value is not the last one
    values.push_back(10);
    REQUIRE(measurements::MeasurementList::getSpread(values) == 47);
    REQUIRE(measurements::MeasurementList::getSpread(std::vector<int>()) == 0);
}
