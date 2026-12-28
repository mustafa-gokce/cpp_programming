#include <iostream>
#include <vector>

#include "include/MeasurementList.h"

int main()
{
    // five humidity values of a sensor in percent, one is too high
    const std::vector<int> values{40, 3, 55, 104, 61};
    const int valueCount = static_cast<int>(values.size());
    std::cout << measurements::MeasurementList::getCountText(valueCount) << '\n';

    // ask once, and again while the answer is out of range
    static constexpr int maximumPercent = 100;
    int minimum = 0;
    do {
        // show which numbers are allowed
        std::cout << "Minimum (0 to 100): ";

        // the answer must be a number
        if (!(std::cin >> minimum)) {
            std::cerr << "Not a number\n";
            return 1;
        }
    } while (minimum < 0 || minimum > maximumPercent);

    // show the mean of the values from the minimum on
    const double mean = measurements::MeasurementList::getMean(values, minimum);
    std::cout << "mean: " << mean << '\n';
}
