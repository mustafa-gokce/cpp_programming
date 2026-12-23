#include "Score.h"

namespace score_hunt {

int getTotal(const std::vector<int> &points)
{
    // wrong on purpose: this loop has a mistake that we hunt
    int sum = 0;
    for (const int point : points) {
        sum += point;
        if (point > MINIMUM_BONUS_ROUND) {
            sum += BONUS;
        }
    }

    // expose the total
    return sum;
}

} // namespace score_hunt
