#include <string>
#include <variant>

#include <catch2/catch_all.hpp>

#include "../include/Setting.h"

class TestSetting
{
public:
    /*
     * Setting test fixture.
     * It has one setting of each type.
     */
    TestSetting()
        : sound(variants::Setting::createSetting("sound", "off"))
        , volume(variants::Setting::createSetting("volume", "70"))
        , room(variants::Setting::createSetting("room", "7th floor"))
    {}

    // delete copy and move operators
    TestSetting(const TestSetting &) = delete;
    TestSetting &operator=(const TestSetting &) = delete;
    TestSetting(TestSetting &&) = delete;
    TestSetting &operator=(TestSetting &&) = delete;

protected:
    const variants::Setting::Setting sound; // setting with a bool
    variants::Setting::Setting volume;      // setting with a number, one test changes it
    const variants::Setting::Setting room;  // setting with a text that starts with a number
};

TEST_CASE_METHOD(TestSetting, "The text decides the type", "[Setting][testType]")
{
    REQUIRE(std::holds_alternative<bool>(sound.value));
    REQUIRE(std::holds_alternative<int>(volume.value));
    REQUIRE(std::holds_alternative<std::string>(room.value));
}

TEST_CASE_METHOD(TestSetting, "Each type has its text", "[Setting][testText]")
{
    REQUIRE(variants::Setting::getText(sound) == "off");
    REQUIRE(variants::Setting::getText(volume) == "70");
    REQUIRE(variants::Setting::getText(room) == "'7th floor'");
}

TEST_CASE_METHOD(TestSetting, "A new value changes the type", "[Setting][testChange]")
{
    volume.value = false;
    REQUIRE(std::get_if<int>(&volume.value) == nullptr);
    REQUIRE(variants::Setting::getText(volume) == "off");
}
