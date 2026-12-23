#include "Average.h"

namespace average {

double getAverage(const std::vector<int> &values)
{
    // an empty list has nothing to divide by, so the answer is 0
    if (values.empty()) {
        return 0.0;
    }

    // add all values
    int sum = 0;
    for (const int value : values) {
        sum += value;
    }

    // divide as decimal numbers, or the part after the point is lost
    return static_cast<double>(sum) / static_cast<double>(values.size());
}

} // namespace average
