#ifndef SONG_SONG_H
#define SONG_SONG_H

#include <string>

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

} // namespace song::Song

#endif // SONG_SONG_H
