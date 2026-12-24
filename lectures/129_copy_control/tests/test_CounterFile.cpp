#include <fstream>
#include <string>

#include <catch2/catch_all.hpp>

#include "../include/CounterFile.h"

class TestCounterFile
{
public:
    /*
     * Counter file test fixture.
     * The file of the counter can be written.
     */
    TestCounterFile()
        : counter("counter.txt")
    {}

public:
    counter_file::CounterFile::CounterFile counter; // counter that starts at zero
};

TEST_CASE_METHOD(TestCounterFile, "Each count is written on its own line", "[CounterFile][testAdd]")
{
    // count two times
    REQUIRE(counter.add());
    REQUIRE(counter.add());
    REQUIRE(counter.getCount() == 2);

    // read the first line of the file
    std::ifstream written("counter.txt");
    std::string line;
    std::getline(written, line);
    REQUIRE(line == "1");

    // read the second line
    std::getline(written, line);
    REQUIRE(line == "2");
}

TEST_CASE_METHOD(TestCounterFile, "Without a file nothing is counted", "[CounterFile][testAdd]")
{
    // this folder does not exist
    counter_file::CounterFile::CounterFile lost("missing/counter.txt");

    // the counter keeps its number
    REQUIRE_FALSE(lost.add());
    REQUIRE(lost.getCount() == 0);
}
