#include "../include/Arguments.h"

#include <sstream>

#include "../include/Settings.h"

namespace thread_pool::Arguments {

std::optional<std::size_t> getThreadCount(const std::string &threadCountAsString)
{
    // text must start with a number, a too large one is refused too
    std::istringstream input(threadCountAsString);
    int number = 0;
    if (!(input >> number)) {
        return std::nullopt;
    }

    // nothing must follow the number, as in 4x
    std::string rest;
    if (input >> rest) {
        return std::nullopt;
    }

    // number must be from 1 to the maximum
    static constexpr int maximum = static_cast<int>(Settings::MAXIMUM_THREAD_COUNT);
    if (number < 1 || number > maximum) {
        return std::nullopt;
    }

    // expose the number of threads
    return static_cast<std::size_t>(number);
}

} // namespace thread_pool::Arguments
