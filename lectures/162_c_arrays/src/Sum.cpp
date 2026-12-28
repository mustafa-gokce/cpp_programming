#include "../include/Sum.h"

#include <numeric>

namespace arrays::Sum {

int getSum(const int *values, const std::size_t count)
{
    // expose the sum, values + count is the address behind the last element
    return std::accumulate(values, values + count, 0);
}

int getSum(const std::array<int, POINT_COUNT> &values)
{
    // expose the sum of all elements
    return std::accumulate(values.cbegin(), values.cend(), 0);
}

int getSum(const std::vector<int> &values)
{
    // expose the sum of all elements
    return std::accumulate(values.cbegin(), values.cend(), 0);
}

} // namespace arrays::Sum
