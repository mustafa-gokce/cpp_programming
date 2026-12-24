#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
    // copy all arguments into a list of texts
    const std::vector<std::string> arguments(argv, argv + argc);

    // show each argument with its index
    for (std::size_t index = 0; index < arguments.size(); ++index) {
        std::cout << index << ": " << arguments[index] << '\n';
    }

    // the program name and one path
    constexpr std::size_t ARGUMENT_COUNT = 2;

    // stop if the path is missing or there is more
    if (arguments.size() != ARGUMENT_COUNT) {
        std::cerr << "Usage: folder_size PATH\n";
        return 1;
    }

    // index 0 is the program, index 1 the path
    const std::string path = arguments[1];
    std::cout << "Path: " << path << '\n';
}
