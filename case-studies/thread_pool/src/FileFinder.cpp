#include "../include/FileFinder.h"

#include <fstream>
#include <functional>
#include <sstream>
#include <system_error>
#include <vector>

#include "../include/Settings.h"
#include "../include/ThreadPool.h"

namespace thread_pool::FileFinder {

/*
 * Get the paths of the files in a folder, folders inside it are left out.
 * A folder that cannot be opened gives no value.
 */
static std::optional<std::vector<filesystem::path>> getFilePaths(const filesystem::path &folder)
{
    // folder must be open, so that its entries can be read
    std::error_code error;
    const filesystem::directory_iterator entries(folder, error);
    if (error) {
        return std::nullopt;
    }

    // keep the path of each file
    std::vector<filesystem::path> paths;
    for (const filesystem::directory_entry &entry : entries) {
        // folders inside this folder are not read
        if (entry.is_regular_file(error)) {
            paths.push_back(entry.path());
        }
    }

    // expose the paths
    return paths;
}

std::optional<std::size_t> getContentHash(const filesystem::path &path)
{
    // file must be open, binary mode reads its bytes as they are, on Windows too
    const std::ifstream input(path, std::ios::binary);
    if (!input) {
        return std::nullopt;
    }

    // copy the whole file into one text
    std::ostringstream content;
    content << input.rdbuf();

    // expose the hash value, equal texts give the same one within one run
    return std::hash<std::string>{}(content.str());
}

std::optional<HashGroups> getHashGroups(const filesystem::path &folder,
                                        const std::size_t threadCount)
{
    // threads must be from 1 to the maximum, a pool without a worker waits for ever
    if (threadCount == 0 || threadCount > Settings::MAXIMUM_THREAD_COUNT) {
        return std::nullopt;
    }

    // files must be listed first, their number is the number of results
    const std::optional<std::vector<filesystem::path>> paths = getFilePaths(folder);
    if (!paths.has_value()) {
        return std::nullopt;
    }

    // the pool is created after both lists, so it ends before them
    std::vector<std::optional<std::size_t>> hashes(paths->size());
    ThreadPool::ThreadPool pool(threadCount);

    // each task writes only its own element, so no lock is needed
    for (std::size_t index = 0; index < paths->size(); ++index) {
        const auto task = [index, &paths, &hashes]() {
            hashes.at(index) = getContentHash(paths->at(index));
        };
        pool.addTask(task);
    }

    // after this call all tasks have written their results
    pool.waitForTasks();

    // put each file into the group of its hash value
    HashGroups groups;
    for (std::size_t index = 0; index < paths->size(); ++index) {
        // every file must be readable
        const std::optional<std::size_t> hash = hashes.at(index);
        if (!hash.has_value()) {
            return std::nullopt;
        }
        groups[hash.value()].insert(paths->at(index).filename().string());
    }

    // expose the groups
    return groups;
}

} // namespace thread_pool::FileFinder
