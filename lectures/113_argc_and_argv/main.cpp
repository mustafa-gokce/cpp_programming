#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <system_error>
#include <vector>

// a shorter name for std::filesystem
namespace filesystem = std::filesystem;

/*
 * Print why a path could not be read.
 */
void printError(const std::string &path, const std::error_code &error);

/*
 * Get the size of one file in bytes.
 * Print why and get no value when it could not be read.
 */
[[nodiscard]] std::optional<std::uintmax_t> getFileSize(const std::string &path);

/*
 * Get the name and the size of each file in a folder, sorted by name.
 * Folders inside this folder are not counted.
 * Print why and get no value when a size could not be read.
 */
[[nodiscard]] std::optional<std::map<std::string, std::uintmax_t>> getFileSizes(
    const std::string &path);

/*
 * Print the size of each file and the total.
 */
void printSizes(const std::map<std::string, std::uintmax_t> &sizes);

int main(int argc, char *argv[])
{
    // copy all arguments into a list of texts
    const std::vector<std::string> arguments(argv, argv + argc);

    // path must be given and nothing else, the program name counts too
    static constexpr std::size_t argumentCount = 2;
    if (arguments.size() != argumentCount) {
        std::cerr << "Usage: folder_size PATH\n";
        return 1;
    }

    // index 0 is the program, index 1 the path
    const std::string path = arguments[1];

    // a path that exists and is no folder is one file
    std::error_code error;
    if (filesystem::exists(path, error) && !filesystem::is_directory(path, error)) {
        const std::optional<std::uintmax_t> size = getFileSize(path);
        if (!size.has_value()) {
            return 1;
        }
        std::cout << path << ": " << size.value() << " bytes\n";
        return 0;
    }

    // every other path must be a folder
    const std::optional<std::map<std::string, std::uintmax_t>> sizes = getFileSizes(path);
    if (!sizes.has_value()) {
        return 1;
    }

    // show the files and the total
    printSizes(sizes.value());
}

void printError(const std::string &path, const std::error_code &error)
{
    std::cerr << path << ": " << error.message() << '\n';
}

std::optional<std::uintmax_t> getFileSize(const std::string &path)
{
    // size must be readable, a failed call puts its reason into error
    std::error_code error;
    const std::uintmax_t size = filesystem::file_size(path, error);
    if (error) {
        printError(path, error);
        return std::nullopt;
    }

    // expose the size
    return size;
}

std::optional<std::map<std::string, std::uintmax_t>> getFileSizes(const std::string &path)
{
    // folder must be open, so that its entries can be read
    std::error_code error;
    const filesystem::directory_iterator entries(path, error);
    if (error) {
        printError(path, error);
        return std::nullopt;
    }

    // iterate over the entries, the map sorts the files by name
    std::map<std::string, std::uintmax_t> sizes;
    for (const filesystem::directory_entry &entry : entries) {
        // folders inside this folder are not counted
        if (entry.is_regular_file(error)) {
            const std::string name = entry.path().filename().string();
            sizes[name] = entry.file_size(error);
            if (error) {
                printError(name, error);
                return std::nullopt;
            }
        }
    }

    // expose the sizes
    return sizes;
}

void printSizes(const std::map<std::string, std::uintmax_t> &sizes)
{
    // print each file and add up the sizes
    std::uintmax_t total = 0;
    for (const auto &[name, size] : sizes) {
        std::cout << name << ": " << size << " bytes\n";
        total += size;
    }

    // print the total
    std::cout << "Total: " << total << " bytes\n";
}
