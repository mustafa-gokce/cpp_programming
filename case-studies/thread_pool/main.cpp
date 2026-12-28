#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>

#include "include/Arguments.h"
#include "include/FileFinder.h"
#include "include/Settings.h"

// shorter names for the namespaces of the arguments, the finder and the settings
namespace Arguments = thread_pool::Arguments;
namespace FileFinder = thread_pool::FileFinder;
namespace Settings = thread_pool::Settings;

// short names for the clock that measures and for the unit of the result
using Clock = std::chrono::steady_clock;
using Milliseconds = std::chrono::milliseconds;

/*
 * Print the groups that may hold copies, then the number of all files.
 */
void printGroups(const FileFinder::HashGroups &groups);

int main(int argc, char *argv[])
{
    // folder and threads must be given, the program name counts too
    static constexpr int argumentCount = 3;
    if (argc != argumentCount) {
        std::cerr << "Usage: thread_pool FOLDER THREADS\n";
        return 1;
    }
    const std::string folder = argv[1];
    const std::string threadCountAsString = argv[2];

    // threads must be right, a wrong number ends the program before a file is read
    const std::optional<std::size_t> threadCount = Arguments::getThreadCount(threadCountAsString);
    if (!threadCount.has_value()) {
        std::cerr << "THREADS must be from 1 to " << Settings::MAXIMUM_THREAD_COUNT;
        std::cerr << ", not " << threadCountAsString << '\n';
        return 1;
    }

    // this clock never goes back, so it is the right one for a duration
    const Clock::time_point start = Clock::now();
    const std::optional<FileFinder::HashGroups> groups
        = FileFinder::getHashGroups(folder, threadCount.value());
    const Clock::time_point end = Clock::now();

    // keep the time between the two points in whole milliseconds
    const Milliseconds spent = std::chrono::duration_cast<Milliseconds>(end - start);

    // groups must exist, no value means that something could not be read
    if (!groups.has_value()) {
        std::cerr << "Cannot read the files in " << folder << '\n';
        return 1;
    }

    // show which files may be copies, and how long the search took
    printGroups(groups.value());
    std::cout << "time: " << spent.count() << " ms\n";
}

void printGroups(const FileFinder::HashGroups &groups)
{
    // a group of two or more files may hold copies
    std::size_t fileCount = 0;
    for (const auto &[hash, names] : groups) {
        fileCount += names.size();

        // a file that is alone in its group has no copy
        if (names.size() > 1) {
            std::cout << "same hash value:";
            std::for_each(names.cbegin(), names.cend(), [](const std::string &name) {
                std::cout << ' ' << name;
            });
            std::cout << '\n';
        }
    }

    // show how many files were read
    std::cout << fileCount << " files checked\n";
}
