#include <cstddef>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "TaskList.h"

TEST_CASE("A new task stands at the end of the list")
{
    // the list has one task, a second one comes in
    std::vector<std::string> tasks{"buy milk"};
    todo::addTask(tasks, "bread");

    // the first task stays where it is
    REQUIRE(tasks.size() == static_cast<std::size_t>(2));
    REQUIRE(tasks.front() == "buy milk");
    REQUIRE(tasks.back() == "bread");
}

TEST_CASE("The numbers go from 1 to the size of the list")
{
    const std::vector<std::string> tasks{"buy milk", "bread"};
    REQUIRE_FALSE(todo::isTaskNumber(tasks, -1));
    REQUIRE_FALSE(todo::isTaskNumber(tasks, 0));
    REQUIRE(todo::isTaskNumber(tasks, 1));
    REQUIRE(todo::isTaskNumber(tasks, 2));
    REQUIRE_FALSE(todo::isTaskNumber(tasks, 3));
}

TEST_CASE("Number 1 marks the first task and no other")
{
    std::vector<std::string> tasks{"buy milk", "bread"};
    REQUIRE(todo::markDone(tasks, 1));
    REQUIRE(tasks.front() == "buy milk (done)");
    REQUIRE(tasks.back() == "bread");
}

TEST_CASE("A task that is done already keeps one mark")
{
    std::vector<std::string> tasks{"buy milk"};
    REQUIRE(todo::markDone(tasks, 1));
    REQUIRE_FALSE(todo::markDone(tasks, 1));
    REQUIRE(tasks.front() == "buy milk (done)");
}

TEST_CASE("A number without a task marks nothing")
{
    std::vector<std::string> tasks{"buy milk"};
    REQUIRE_FALSE(todo::markDone(tasks, 0));
    REQUIRE_FALSE(todo::markDone(tasks, 2));
    REQUIRE(tasks.front() == "buy milk");
}
