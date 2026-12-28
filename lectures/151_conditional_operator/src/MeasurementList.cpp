#include "../include/MeasurementList.h"

namespace measurements::MeasurementList {

double getMean(const std::vector<int> &values, const int minimum)
{
    // add up the values that count
    int sum = 0;
    int count = 0;
    for (const int value : values) {
        // value must reach the minimum, otherwise the loop goes on with the next one
        if (value < minimum) {
            continue;
        }

        // the value counts
        sum += value;
        ++count;
    }

    // never divide by zero
    return count == 0 ? 0.0 : static_cast<double>(sum) / count;
}

std::string getCountText(const int count)
{
    // one line chooses the word, so it can be const
    const std::string word = count == 1 ? "value" : "values";

    // put the number in front of its word
    return std::to_string(count) + " " + word;
}

} // namespace measurements::MeasurementList
