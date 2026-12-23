#include "../include/Song.h"

namespace song {

std::string getLengthText(const Song &song)
{
    // whole minutes and the seconds left
    constexpr int SECONDS_PER_MINUTE = 60;
    const int minutes = song.seconds / SECONDS_PER_MINUTE;
    const int rest = song.seconds % SECONDS_PER_MINUTE;

    // below 10 the rest needs a zero
    constexpr int TWO_DIGITS = 10;
    std::string separator = ":";
    if (rest < TWO_DIGITS) {
        separator = ":0";
    }

    return std::to_string(minutes) + separator + std::to_string(rest);
}

int getTotalSeconds(const std::vector<Song> &songs)
{
    // start with 0 and add each song
    int total = 0;
    for (const Song &song : songs) {
        total += song.seconds;
    }

    return total;
}

std::optional<Song> getSongWithTitle(const std::vector<Song> &songs, const std::string &title)
{
    // the first song with this title ends the search
    for (const Song &song : songs) {
        if (song.title == title) {
            return song;
        }
    }

    // no song has this title
    return std::nullopt;
}

} // namespace song
