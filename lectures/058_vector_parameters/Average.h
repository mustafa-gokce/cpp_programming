#ifndef AVERAGE_AVERAGE_H
#define AVERAGE_AVERAGE_H

#include <vector>

namespace average {

/*
 * Get the average of the values, or 0 for an empty list.
 * The sum of the values must fit into an int.
 */
[[nodiscard]] double getAverage(const std::vector<int> &values);

} // namespace average

#endif // AVERAGE_AVERAGE_H
