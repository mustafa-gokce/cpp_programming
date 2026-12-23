#include <iostream>
#include <vector>

int main()
{
    // the points of a player, one value for each round
    std::vector<int> points{7, 4, 9};

    // how many values there are, and the first and the last one
    std::cout << "Rounds: " << points.size() << "\n";
    std::cout << "First: " << points.front() << "\n";
    std::cout << "Last: " << points.back() << "\n";

    // an index counts from zero, so index 1 is the second value
    std::cout << "Index 0: " << points[0] << "\n";
    std::cout << "Index 1: " << points[1] << "\n";

    // one more round is played
    points.push_back(6);
    std::cout << "Rounds: " << points.size() << ", last: " << points.back() << "\n";

    // take the last round away again
    points.pop_back();
    std::cout << "Rounds: " << points.size() << ", last: " << points.back() << "\n";
}
