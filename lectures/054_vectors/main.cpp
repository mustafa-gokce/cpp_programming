#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    // the points of a player, one value for each round, they are doubled below
    std::vector<int> points{7, 4, 9};

    // how many values there are
    std::cout << "Rounds: " << points.size() << "\n";

    // the index starts at 0 and stays below the size, people count the rounds from 1
    for (std::size_t index = 0; index < points.size(); ++index) {
        std::cout << "round " << index + 1 << ": " << points[index] << "\n";
    }

    // add the points of all rounds, here no index is needed
    int total = 0;
    for (const int point : points) {
        total += point;
    }
    std::cout << "Total: " << total << "\n";

    // double every value in the list: with & the name point is the element itself, not a copy
    for (int &point : points) {
        point = point * 2;
    }

    // show the new points in one line
    std::cout << "Doubled:";
    for (const int point : points) {
        std::cout << " " << point;
    }
    std::cout << "\n";

    // the games that were played, & reads each text without making a copy of it
    const std::vector<std::string> games{"darts", "cards", "chess"};
    for (const std::string &game : games) {
        std::cout << "game: " << game << "\n";
    }
}
