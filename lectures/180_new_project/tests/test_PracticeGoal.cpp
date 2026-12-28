#include <catch2/catch_all.hpp>

#include "../include/PracticeGoal.h"

class TestPracticeGoal
{
public:
    /*
     * Practice goal test fixture.
     * The goal is one hour.
     */
    TestPracticeGoal()
        : goal(60)
    {}

    // delete copy and move operators
    TestPracticeGoal(const TestPracticeGoal &) = delete;
    TestPracticeGoal &operator=(const TestPracticeGoal &) = delete;
    TestPracticeGoal(TestPracticeGoal &&) = delete;
    TestPracticeGoal &operator=(TestPracticeGoal &&) = delete;

protected:
    my_project::PracticeGoal::PracticeGoal goal; // goal of one hour
};

TEST_CASE_METHOD(TestPracticeGoal,
                 "Practised minutes count down to zero and no further",
                 "[PracticeGoal][testMinutesLeft]")
{
    // 25 of the 60 minutes are done
    REQUIRE(goal.addMinutes(25));
    REQUIRE(goal.getMinutesLeft() == 35);

    // more than the rest leaves nothing
    REQUIRE(goal.addMinutes(40));
    REQUIRE(goal.getMinutesLeft() == 0);
}

TEST_CASE_METHOD(TestPracticeGoal,
                 "Minutes that are not above zero are refused",
                 "[PracticeGoal][testRefused]")
{
    REQUIRE_FALSE(goal.addMinutes(0));
    REQUIRE_FALSE(goal.addMinutes(-5));
    REQUIRE(goal.getMinutesLeft() == 60);
}
