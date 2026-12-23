#include <iostream>
#include <vector>

#include "Score.h"

int main()
{
    // the points of a player, one value for each round
    const std::vector<int> points{7, 12, 10};

    const int total = score_hunt::getTotal(points);
    std::cout << "Total: " << total << "\n";
}
