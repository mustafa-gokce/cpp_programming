#include <cstddef>
#include <optional>
#include <string>

#include <catch2/catch_all.hpp>

#include "../include/Arguments.h"
#include "../include/Settings.h"

using namespace thread_pool;

TEST_CASE("A whole number within the limits is read", "[Arguments][testThreadCount]")
{
    REQUIRE(Arguments::getThreadCount("1") == static_cast<std::size_t>(1));
    REQUIRE(Arguments::getThreadCount("4") == static_cast<std::size_t>(4));
    REQUIRE(Arguments::getThreadCount(std::to_string(Settings::MAXIMUM_THREAD_COUNT))
            == Settings::MAXIMUM_THREAD_COUNT);
}

TEST_CASE("A number outside the limits is refused", "[Arguments][testThreadCount]")
{
    REQUIRE(Arguments::getThreadCount("0") == std::nullopt);
    REQUIRE(Arguments::getThreadCount("-1") == std::nullopt);
    REQUIRE(Arguments::getThreadCount(std::to_string(Settings::MAXIMUM_THREAD_COUNT + 1))
            == std::nullopt);
    REQUIRE(Arguments::getThreadCount("99999999999") == std::nullopt);
}

TEST_CASE("A text that is no number is refused", "[Arguments][testThreadCount]")
{
    REQUIRE(Arguments::getThreadCount("four") == std::nullopt);
    REQUIRE(Arguments::getThreadCount("4x") == std::nullopt);
    REQUIRE(Arguments::getThreadCount("") == std::nullopt);
}
