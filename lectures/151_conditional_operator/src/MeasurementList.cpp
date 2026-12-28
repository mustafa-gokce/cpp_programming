#include "../include/MeasurementList.h"

#include <algorithm>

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

void removeBelow(std::vector<int> &values, const int minimum)
{
    // the values that stay move to the front, the list keeps its size
    const auto isBelowMinimum = [minimum](const int value) { return value < minimum; };
    const std::vector<int>::iterator newEnd = std::remove_if(values.begin(),
                                                             values.end(),
                                                             isBelowMinimum);

    // cut off the rest
    values.erase(newEnd, values.end());
}

void limitToPercent(std::vector<int> &values)
{
    // the result of the lambda takes the place of the value in the list
    std::transform(values.cbegin(), values.cend(), values.begin(), [](const int value) {
        return std::clamp(value, 0, MAXIMUM_PERCENT);
    });
}

int getSpread(const std::vector<int> &values)
{
    // the list must have a first value
    if (values.empty()) {
        return 0;
    }

    // keep the smallest and the largest value that the lambda has seen
    int smallest = values.front();
    int largest = smallest;
    std::for_each(values.cbegin(), values.cend(), [&smallest, &largest](const int value) {
        smallest = std::min(smallest, value);
        largest = std::max(largest, value);
    });

    // the spread is the distance between the two
    return largest - smallest;
}

} // namespace measurements::MeasurementList
