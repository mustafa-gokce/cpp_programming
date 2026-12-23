#include <iostream>
#include <vector>

#include "include/Song.h"

int main()
{
    // three songs in one list
    const std::vector<song::Song::Song> playlist{
        {"Morning Rain", 65},
        {"Long Road", 200},
        {"Night Train", 125},
    };

    // one line for each song
    for (const song::Song::Song &song : playlist) {
        std::cout << song.title << ", " << song::Song::getLengthText(song) << "\n";
    }

    // the length of the whole list
    const int total = song::Song::getTotalSeconds(playlist);
    std::cout << "Total: " << total << " seconds\n";
}
