#include <algorithm>
#include <iostream>
#include <vector>

#include "include/MeasurementList.h"

/*
 * Print all values in one line.
 */
void printValues(const std::vector<int> &values);

int main()
{
    // five humidity values of a sensor in percent, one is too high
    std::vector<int> values{40, 3, 55, 104, 61};
    const int valueCount = static_cast<int>(values.size());
    std::cout << measurements::MeasurementList::getCountText(valueCount) << '\n';

    // ask once, and again while the answer is out of range
    int minimum = 0;
    do {
        // show which numbers are allowed
        std::cout << "Minimum (0 to 100): ";

        // the answer must be a number
        if (!(std::cin >> minimum)) {
            std::cerr << "Not a number\n";
            return 1;
        }
    } while (minimum < 0 || minimum > measurements::MeasurementList::MAXIMUM_PERCENT);

    // show the mean of the values from the minimum on
    const double mean = measurements::MeasurementList::getMean(values, minimum);
    std::cout << "mean: " << mean << '\n';

    // remove the values below the minimum from the list
    measurements::MeasurementList::removeBelow(values, minimum);
    printValues(values);

    // the humidity cannot be more than 100 percent
    measurements::MeasurementList::limitToPercent(values);
    printValues(values);

    // show how far apart the values are
    const int spread = measurements::MeasurementList::getSpread(values);
    std::cout << "spread: " << spread << '\n';
}

void printValues(const std::vector<int> &values)
{
    // a blank keeps the values apart
    const auto printValue = [](const int value) { std::cout << value << ' '; };
    std::for_each(values.cbegin(), values.cend(), printValue);
    std::cout << '\n';
}
