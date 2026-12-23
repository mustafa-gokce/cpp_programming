#ifndef SONG_SONG_H
#define SONG_SONG_H

#include <string>
#include <vector>

namespace song::Song {

/*
 * A song: values that belong together.
 */
struct Song
{
    const std::string title; // name of the song
    const int seconds = 0;   // length in seconds
};

/*
 * Get the length as minutes and seconds, such as 1:05.
 * The seconds of the song must be 0 or more.
 */
[[nodiscard]] std::string getLengthText(const Song &song);

/*
 * Get the length of all songs together, in seconds.
 * The seconds of each song must be 0 or more.
 */
[[nodiscard]] int getTotalSeconds(const std::vector<Song> &songs);

} // namespace song::Song

#endif // SONG_SONG_H
