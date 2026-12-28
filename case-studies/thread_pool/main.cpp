#include <algorithm>
#include <cstddef>
#include <iostream>
#include <optional>
#include <string>

#include "include/FileFinder.h"

/*
 * Print the groups that may hold copies, then the number of all files.
 */
void printGroups(const thread_pool::FileFinder::HashGroups &groups);

int main(int argc, char *argv[])
{
    // folder must be given, the program name counts too
    static constexpr int argumentCount = 2;
    if (argc != argumentCount) {
        std::cerr << "Usage: thread_pool FOLDER\n";
        return 1;
    }
    const std::string folder = argv[1];

    // groups must exist, no value means that something could not be read
    const std::optional<thread_pool::FileFinder::HashGroups> groups
        = thread_pool::FileFinder::getHashGroups(folder);
    if (!groups.has_value()) {
        std::cerr << "Cannot read the files in " << folder << '\n';
        return 1;
    }

    // show which files may be copies
    printGroups(groups.value());
}

void printGroups(const thread_pool::FileFinder::HashGroups &groups)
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
