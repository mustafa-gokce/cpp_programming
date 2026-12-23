#include <catch2/catch_all.hpp>

#include "../include/Tank.h"

class TestTank
{
public:
    /*
     * Water tank test fixture.
     * The tank holds 50 of 100 litres.
     */
    TestTank()
        : tank(100)
    {
        REQUIRE(this->tank.fill(50));
    }

public:
    tank::Tank::Tank tank; // tank with 50 of 100 litres
};

TEST_CASE_METHOD(TestTank, "Fill adds water", "[Tank][testFill]")
{
    REQUIRE(tank.fill(20));
    REQUIRE(tank.getAmount() == 70);
}

TEST_CASE_METHOD(TestTank, "Use takes water out", "[Tank][testUse]")
{
    REQUIRE(tank.use(20));
    REQUIRE(tank.getAmount() == 30);
}

TEST_CASE_METHOD(TestTank, "The last litre still fits", "[Tank][testFill]")
{
    REQUIRE(tank.fill(50));
    REQUIRE(tank.getAmount() == 100);
}

TEST_CASE_METHOD(TestTank, "All water can be used", "[Tank][testUse]")
{
    REQUIRE(tank.use(50));
    REQUIRE(tank.getAmount() == 0);
}

TEST_CASE_METHOD(TestTank, "Zero litres are no mistake", "[Tank][testAmount]")
{
    REQUIRE(tank.fill(0));
    REQUIRE(tank.use(0));
}

TEST_CASE_METHOD(TestTank, "Too much water is refused", "[Tank][testFill]")
{
    REQUIRE_FALSE(tank.fill(60));
    REQUIRE(tank.getAmount() == 50);
}

TEST_CASE_METHOD(TestTank, "A wrong amount changes nothing", "[Tank][testAmount]")
{
    REQUIRE_FALSE(tank.use(60));
    REQUIRE_FALSE(tank.use(-20));
    REQUIRE_FALSE(tank.fill(-20));
    REQUIRE(tank.getAmount() == 50);
}

TEST_CASE_METHOD(TestTank, "A negative capacity becomes zero", "[Tank][testCapacity]")
{
    const tank::Tank::Tank anotherTank(-5);
    REQUIRE(anotherTank.getCapacity() == 0);
}
