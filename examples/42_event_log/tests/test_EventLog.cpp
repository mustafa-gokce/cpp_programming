#include <sstream>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/EventLog.h"

// two events
class TestEventLog
{
public:
    TestEventLog()
        : events{"server started", "backup finished"}
    {}

public:
    std::vector<std::string> events; // what is written and read
};

TEST_CASE_METHOD(TestEventLog, "Each event is written on its own line", "[EventLog][testWrite]")
{
    // the text stays in memory
    std::ostringstream output;
    event_log::EventLog::write(output, events);

    REQUIRE(output.str() == "server started\nbackup finished\n");
}

TEST_CASE_METHOD(TestEventLog, "Each line is read as one event", "[EventLog][testRead]")
{
    // a text takes the place of the file
    std::istringstream input("server started\nbackup finished\n");

    REQUIRE(event_log::EventLog::read(input) == events);
}

TEST_CASE_METHOD(TestEventLog, "An empty input gives no events", "[EventLog][testRead]")
{
    std::istringstream input("");

    REQUIRE(event_log::EventLog::read(input).empty());
}
