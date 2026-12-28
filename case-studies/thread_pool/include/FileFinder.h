#ifndef THREAD_POOL_FILE_FINDER_H
#define THREAD_POOL_FILE_FINDER_H

#include <cstddef>
#include <filesystem>
#include <map>
#include <optional>
#include <set>
#include <string>

namespace thread_pool::FileFinder {

/*
 * Shorter name for std::filesystem.
 */
namespace filesystem = std::filesystem;

/*
 * Names of files, grouped by the hash value of their content.
 */
using HashGroups = std::map<std::size_t, std::set<std::string>>;

/*
 * Get the hash value of the whole content of a file.
 * A file that cannot be opened gives no value.
 */
[[nodiscard]] std::optional<std::size_t> getContentHash(const filesystem::path &path);

/*
 * Get the files of a folder in groups, one group for each hash value.
 * Equal files share a group, but a group does not prove that they are equal.
 * The worker threads of a pool read the files, one thread if no number is given.
 * A folder or a file that cannot be opened gives no value.
 * No threads or more threads than the maximum give no value either.
 */
[[nodiscard]] std::optional<HashGroups> getHashGroups(const filesystem::path &folder,
                                                      std::size_t threadCount = 1);

} // namespace thread_pool::FileFinder

#endif // THREAD_POOL_FILE_FINDER_H
