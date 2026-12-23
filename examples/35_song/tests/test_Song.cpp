#include <catch2/catch_all.hpp>

#include "../include/Song.h"

TEST_CASE("65 seconds are written as 1:05")
{
    const song::Song shortSong{"Test", 65};

    REQUIRE(song::getLengthText(shortSong) == "1:05");
}

TEST_CASE("70 seconds are written as 1:10")
{
    const song::Song longerSong{"Test", 70};

    REQUIRE(song::getLengthText(longerSong) == "1:10");
}
