#include <catch2/catch_all.hpp>

#include "../include/Tank.h"

// what every test of the tank needs
class TestTank
{
public:
    /*
     * Create a tank with 50 of 100 litres.
     */
    TestTank()
        : tank(100)
    {
        tank.fill(50);
    }

public:
    tank::Tank::Tank tank; // new for each test
};

TEST_CASE_METHOD(TestTank, "Fill adds water", "[Tank][testFill]")
{
    tank.fill(20);

    REQUIRE(tank.getAmount() == 70);
}

TEST_CASE_METHOD(TestTank, "Use takes water out", "[Tank][testUse]")
{
    tank.use(20);

    REQUIRE(tank.getAmount() == 30);
}

TEST_CASE_METHOD(TestTank, "Too much water is refused", "[Tank][testFill]")
{
    tank.fill(60);

    REQUIRE(tank.getAmount() == 50);
}
