#include <catch2/catch_all.hpp>

#include "Score.h"

TEST_CASE("A round with exactly 10 points earns the bonus")
{
    REQUIRE(score_hunt::getTotal({10}) == 15);
}
