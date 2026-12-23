#include "Score.h"

namespace score_hunt {

int getTotal(const std::vector<int> &points)
{
    // add every round, and the bonus of each round that earns one
    int sum = 0;
    for (const int point : points) {
        sum += point;
        if (point >= MINIMUM_BONUS_ROUND) {
            sum += BONUS;
        }
    }

    // expose the total
    return sum;
}

} // namespace score_hunt
