#ifndef MEASUREMENTS_MEASUREMENT_LIST_H
#define MEASUREMENTS_MEASUREMENT_LIST_H

#include <string>
#include <vector>

namespace measurements::MeasurementList {

/*
 * Limits of a value in percent.
 */
constexpr int MAXIMUM_PERCENT = 100; // highest humidity in percent

/*
 * Get the mean of the values that are not below the minimum.
 * It is zero when there is no such value.
 */
[[nodiscard]] double getMean(const std::vector<int> &values, int minimum);

/*
 * Get a number with its word, such as 1 value or 3 values.
 */
[[nodiscard]] std::string getCountText(int count);

/*
 * Remove every value that is below the minimum.
 */
void removeBelow(std::vector<int> &values, int minimum);

/*
 * Bring every value into the range from 0 to 100 percent.
 */
void limitToPercent(std::vector<int> &values);

/*
 * Get the difference between the largest and the smallest value.
 * It is zero for an empty list.
 */
[[nodiscard]] int getSpread(const std::vector<int> &values);

} // namespace measurements::MeasurementList

#endif // MEASUREMENTS_MEASUREMENT_LIST_H
