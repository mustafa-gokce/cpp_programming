#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>

// a shorter name for std::filesystem
namespace filesystem = std::filesystem;

int main(int argc, char *argv[])
{
    // folder must be given, the program name counts too
    static constexpr int argumentCount = 2;
    if (argc != argumentCount) {
        std::cerr << "Usage: make_files FOLDER\n";
        return 1;
    }
    const filesystem::path folder = argv[1];

    // a folder that cannot be created shows when the first file is written
    std::error_code error;
    filesystem::create_directories(folder, error);

    // two files get each content, so there are copies to find, large files give the threads work
    static constexpr int contentCount = 100;
    static constexpr std::size_t fillerSize = 1000000;
    const std::string filler(fillerSize, 'x');
    for (int number = 0; number < contentCount; ++number) {
        // the number in front makes this content differ from the others
        const std::string content = std::to_string(number) + filler;
        const std::string name = "file_" + std::to_string(number);
        std::ofstream original(folder / (name + ".txt"), std::ios::binary);
        std::ofstream copy(folder / (name + "_copy.txt"), std::ios::binary);
        original << content;
        copy << content;

        // both files must be written completely
        if (!original.flush() || !copy.flush()) {
            std::cerr << "Cannot write the files in " << folder.string() << '\n';
            return 1;
        }
    }

    // show how many files are there now
    static constexpr int filesPerContent = 2;
    std::cout << contentCount * filesPerContent << " files written\n";
}
