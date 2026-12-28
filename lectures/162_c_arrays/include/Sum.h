#ifndef ARRAYS_SUM_H
#define ARRAYS_SUM_H

#include <array>
#include <cstddef>
#include <vector>

namespace arrays::Sum {

/*
 * Size of the arrays with a fixed number of elements.
 */
constexpr std::size_t POINT_COUNT = 3; // number of points

/*
 * Get the sum of the values.
 * A C array arrives as the address of its first element, so the caller also passes the count.
 * A std::array and a std::vector know their own size.
 */
[[nodiscard]] int getSum(const int *values, std::size_t count);
[[nodiscard]] int getSum(const std::array<int, POINT_COUNT> &values);
[[nodiscard]] int getSum(const std::vector<int> &values);

} // namespace arrays::Sum

#endif // ARRAYS_SUM_H
