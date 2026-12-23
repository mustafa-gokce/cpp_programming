#include <iostream>
#include <optional>
#include <string>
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

    // one title is in the list, the other is not
    const std::vector<std::string> wantedTitles{"Long Road", "Blue Sky"};
    for (const std::string &title : wantedTitles) {
        // ask first, then use the value
        const std::optional<song::Song::Song> found = song::Song::getSongWithTitle(playlist, title);
        if (found.has_value()) {
            std::cout << "Found: " << found.value().title << "\n";
        } else {
            std::cout << "Not found: " << title << "\n";
        }
    }
}
