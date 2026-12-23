#include <cstddef>
#include <iostream>
#include <vector>

/*
 * Get the points of one round, the first round has the index 0.
 */
[[nodiscard]] int getRoundPoints(const std::vector<int> &points, std::size_t index);

int main()
{
    // wrong on purpose: this program crashes, and we hunt the reason
    const std::vector<int> points{7, 12, 10};

    // there are three rounds, so we ask for round 3
    std::cout << "Last round: " << getRoundPoints(points, 3) << "\n";
}

int getRoundPoints(const std::vector<int> &points, const std::size_t index)
{
    // at() checks the index, and a wrong one ends this program
    return points.at(index);
}
