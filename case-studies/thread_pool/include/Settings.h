#ifndef THREAD_POOL_SETTINGS_H
#define THREAD_POOL_SETTINGS_H

#include <cstddef>

namespace thread_pool::Settings {

/*
 * Threads of the pool and their limit.
 */
constexpr std::size_t MAXIMUM_THREAD_COUNT = 64; // most threads, each costs memory

} // namespace thread_pool::Settings

#endif // THREAD_POOL_SETTINGS_H
