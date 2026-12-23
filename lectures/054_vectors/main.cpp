#include <cstddef>
#include <iostream>
#include <vector>

int main()
{
    // the points of a player, one value for each round
    const std::vector<int> points{7, 4, 9};

    // how many values there are
    std::cout << "Rounds: " << points.size() << "\n";

    // the index starts at 0 and stays below the size, people count the rounds from 1
    for (std::size_t index = 0; index < points.size(); ++index) {
        std::cout << "round " << index + 1 << ": " << points[index] << "\n";
    }

    // add the points of all rounds
    int total = 0;
    for (std::size_t index = 0; index < points.size(); ++index) {
        total += points[index];
    }
    std::cout << "Total: " << total << "\n";
}
