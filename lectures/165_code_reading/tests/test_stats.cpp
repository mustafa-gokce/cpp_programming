#include <sstream>

#include <catch2/catch_all.hpp>

#include "../stats.h"

class TestWordStats
{
public:
    /*
     * Word statistics test fixture.
     */
    TestWordStats()
        : testText("The sensor reads the room - then")
    {}

    // delete copy and move operators
    TestWordStats(const TestWordStats &) = delete;
    TestWordStats &operator=(const TestWordStats &) = delete;
    TestWordStats(TestWordStats &&) = delete;
    TestWordStats &operator=(TestWordStats &&) = delete;

protected:
    std::istringstream testText; // text with six words and a dash
    word_stats testStats;        // statistics without any word
};

TEST_CASE_METHOD(TestWordStats, "Every word is counted, a dash is not", "[WordStats][testAdd]")
{
    // without a minimum length every word is counted
    testStats.add(testText);

    // the two words "The" and "the" are one word for the program
    REQUIRE(testStats.count() == 6);
    REQUIRE(testStats.words().size() == static_cast<std::size_t>(5));
    REQUIRE(testStats.count("the") == 2);
}

TEST_CASE_METHOD(TestWordStats,
                 "A word below the minimum length is not counted",
                 "[WordStats][testMinimumLength]")
{
    // words with fewer letters are left out
    static constexpr std::size_t minimumLength = 4;
    testStats.add(testText, minimumLength);

    // "room" has exactly four letters and stays, "the" has three
    REQUIRE(testStats.count() == 4);
    REQUIRE(testStats.count("room") == 1);
    REQUIRE(testStats.count("the") == 0);
}
