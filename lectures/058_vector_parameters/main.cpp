#include <iostream>
#include <vector>

#include "Average.h"

/*
 * Print the points of a list in one line.
 */
void printPoints(const std::vector<int> &points);

int main()
{
    // the points of a player, one value for each round
    const std::vector<int> points{7, 4, 9, 6};

    // first the values, then their average
    printPoints(points);
    std::cout << "Average: " << average::getAverage(points) << "\n";
}

void printPoints(const std::vector<int> &points)
{
    // std::cout cannot print a vector, so we print one value after the other
    std::cout << "Points:";
    for (const int point : points) {
        std::cout << " " << point;
    }
    std::cout << "\n";
}
