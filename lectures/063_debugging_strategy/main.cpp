#include <iostream>
#include <vector>

#include "Score.h"

int main()
{
    // the points of a player, one value for each round
    const std::vector<int> points{7, 12, 10};

    // the total contains the bonus of each good round
    const int total = score_hunt::getTotal(points);
    std::cout << "Total: " << total << "\n";
}
