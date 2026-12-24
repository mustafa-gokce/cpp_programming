#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <map>
#include <string>
#include <system_error>
#include <vector>

// a shorter name for std::filesystem
namespace filesystem = std::filesystem;

/*
 * Print why a path could not be read.
 */
void printError(const std::string &path, const std::error_code &error);

int main(int argc, char *argv[])
{
    // copy all arguments into a list of texts
    const std::vector<std::string> arguments(argv, argv + argc);

    // the program name and one path
    constexpr std::size_t ARGUMENT_COUNT = 2;

    // stop if the path is missing or there is more
    if (arguments.size() != ARGUMENT_COUNT) {
        std::cerr << "Usage: folder_size PATH\n";
        return 1;
    }

    // index 0 is the program, index 1 the path
    const std::string path = arguments[1];

    // a failed call puts its reason here
    std::error_code error;

    // a path that exists and is no folder is one file
    if (filesystem::exists(path, error) && !filesystem::is_directory(path, error)) {
        const std::uintmax_t size = filesystem::file_size(path, error);
        if (error) {
            printError(path, error);
            return 1;
        }
        std::cout << path << ": " << size << " bytes\n";
        return 0;
    }

    // open the folder to read its entries
    const filesystem::directory_iterator entries(path, error);
    if (error) {
        printError(path, error);
        return 1;
    }

    // name and size of each file, sorted by name
    std::map<std::string, std::uintmax_t> sizes;
    for (const filesystem::directory_entry &entry : entries) {
        // folders inside this folder are not counted
        if (entry.is_regular_file(error)) {
            const std::string name = entry.path().filename().string();
            sizes[name] = entry.file_size(error);
            if (error) {
                printError(name, error);
                return 1;
            }
        }
    }

    // print each file and add up the sizes
    std::uintmax_t total = 0;
    for (const auto &[name, size] : sizes) {
        std::cout << name << ": " << size << " bytes\n";
        total += size;
    }
    std::cout << "Total: " << total << " bytes\n";
}

void printError(const std::string &path, const std::error_code &error)
{
    std::cerr << path << ": " << error.message() << '\n';
}
