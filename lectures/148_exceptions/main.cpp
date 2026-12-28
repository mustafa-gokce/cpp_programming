#include <exception>
#include <iostream>
#include <string>

#include "include/Percent.h"

int main(int argc, char *argv[])
{
    // two arguments must be there, the name of the program and one word with the number
    static constexpr int argumentCount = 2;
    if (argc != argumentCount) {
        std::cerr << "Usage: percent NUMBER\n";
        return 1;
    }
    const std::string word = argv[1];

    // std::stoi throws when no number stands in front, the constructor for a wrong number
    try {
        const percent::Percent::Percent percentage(std::stoi(word));
        std::cout << "Percentage: " << percentage.getValue() << '\n';
    } catch (const std::exception &error) {
        // what() gives the text that came with the exception
        std::cerr << "Not possible: " << error.what() << '\n';
        return 1;
    }
}
