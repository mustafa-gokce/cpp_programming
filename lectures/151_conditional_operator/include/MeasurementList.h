#ifndef MEASUREMENTS_MEASUREMENT_LIST_H
#define MEASUREMENTS_MEASUREMENT_LIST_H

#include <string>
#include <vector>

namespace measurements::MeasurementList {

/*
 * Get the mean of the values that are not below the minimum.
 * It is zero when there is no such value.
 */
[[nodiscard]] double getMean(const std::vector<int> &values, int minimum);

/*
 * Get a number with its word, such as 1 value or 3 values.
 */
[[nodiscard]] std::string getCountText(int count);

} // namespace measurements::MeasurementList

#endif // MEASUREMENTS_MEASUREMENT_LIST_H
