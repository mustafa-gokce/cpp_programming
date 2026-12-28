#ifndef THREAD_POOL_ARGUMENTS_H
#define THREAD_POOL_ARGUMENTS_H

#include <cstddef>
#include <optional>
#include <string>

namespace thread_pool::Arguments {

/*
 * Get the number of threads that a text names.
 * Only a whole number from 1 to the maximum gives a value.
 */
[[nodiscard]] std::optional<std::size_t> getThreadCount(const std::string &threadCountAsString);

} // namespace thread_pool::Arguments

#endif // THREAD_POOL_ARGUMENTS_H
