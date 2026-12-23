#include "../include/Song.h"

namespace song::Song {

std::string getLengthText(const Song &song)
{
    // whole minutes and the seconds left
    static constexpr int secondsPerMinute = 60;
    const int minutes = song.seconds / secondsPerMinute;
    const int rest = song.seconds % secondsPerMinute;

    // below 10 the rest needs a zero
    static constexpr int twoDigits = 10;
    std::string separator = ":";
    if (rest < twoDigits) {
        separator = ":0";
    }

    // expose the length, for example 3:05
    return std::to_string(minutes) + separator + std::to_string(rest);
}

int getTotalSeconds(const std::vector<Song> &songs)
{
    // start with 0 and add each song
    int total = 0;
    for (const Song &song : songs) {
        total += song.seconds;
    }

    // expose the total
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

} // namespace song::Song
