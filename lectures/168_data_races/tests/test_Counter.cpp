#include <thread>

#include <catch2/catch_all.hpp>

#include "../include/Counter.h"

class TestCounter
{
public:
    /*
     * Counter test fixture.
     * The counter starts at zero.
     */
    TestCounter() = default;

    // delete copy and move operators
    TestCounter(const TestCounter &) = delete;
    TestCounter &operator=(const TestCounter &) = delete;
    TestCounter(TestCounter &&) = delete;
    TestCounter &operator=(TestCounter &&) = delete;

protected:
    shared_counter::Counter::Counter testCounter; // shared by the threads of a test
};

TEST_CASE_METHOD(TestCounter, "Two threads lose no step", "[Counter][testAdd]")
{
    // the work of one thread, the same as in the program
    static constexpr int stepCount = 1000000;
    const auto countUp = [this]() {
        for (int step = 0; step < stepCount; ++step) {
            testCounter.add();
        }
    };

    // both threads add to the same counter at the same time
    std::thread first(countUp);
    std::thread second(countUp);
    first.join();
    second.join();

    // every step of both threads counts
    REQUIRE(testCounter.getValue() == 2 * stepCount);
}
