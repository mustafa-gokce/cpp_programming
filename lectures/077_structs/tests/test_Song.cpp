#include <catch2/catch_all.hpp>

#include "../include/Song.h"

TEST_CASE("65 seconds are written as 1:05")
{
    const song::Song::Song shortSong{"Test", 65};
    REQUIRE(song::Song::getLengthText(shortSong) == "1:05");
}

TEST_CASE("70 seconds are written as 1:10")
{
    const song::Song::Song longerSong{"Test", 70};
    REQUIRE(song::Song::getLengthText(longerSong) == "1:10");
}

TEST_CASE("The total of 65 and 200 seconds is 265")
{
    const std::vector<song::Song::Song> songs{{"First", 65}, {"Second", 200}};
    REQUIRE(song::Song::getTotalSeconds(songs) == 265);
}

TEST_CASE("The total of an empty list is 0")
{
    const std::vector<song::Song::Song> noSongs;
    REQUIRE(song::Song::getTotalSeconds(noSongs) == 0);
}

TEST_CASE("A title in the list gives its song")
{
    const std::vector<song::Song::Song> songs{{"First", 65}, {"Second", 200}};
    const std::optional<song::Song::Song> found = song::Song::getSongWithTitle(songs, "Second");
    REQUIRE(found.has_value());
    REQUIRE(found.value().seconds == 200);
}

TEST_CASE("A title that is not in the list gives no value")
{
    const std::vector<song::Song::Song> songs{{"First", 65}, {"Second", 200}};
    const std::optional<song::Song::Song> found = song::Song::getSongWithTitle(songs, "Third");
    REQUIRE_FALSE(found.has_value());
}
