#include "../include/FileFinder.h"

#include <fstream>
#include <functional>
#include <sstream>
#include <system_error>

namespace thread_pool::FileFinder {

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

std::optional<HashGroups> getHashGroups(const filesystem::path &folder)
{
    // folder must be open, so that its entries can be read
    std::error_code error;
    const filesystem::directory_iterator entries(folder, error);
    if (error) {
        return std::nullopt;
    }

    // put each file into the group of its hash value
    HashGroups groups;
    for (const filesystem::directory_entry &entry : entries) {
        // folders inside this folder are not read
        if (entry.is_regular_file(error)) {
            // every file must be readable
            const std::optional<std::size_t> hash = getContentHash(entry.path());
            if (!hash.has_value()) {
                return std::nullopt;
            }
            groups[hash.value()].insert(entry.path().filename().string());
        }
    }

    // expose the groups
    return groups;
}

} // namespace thread_pool::FileFinder
