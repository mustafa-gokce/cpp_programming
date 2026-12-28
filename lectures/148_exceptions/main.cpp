#include <exception>
#include <iostream>
#include <string>

int main(int argc, char *argv[])
{
    // two arguments must be there, the name of the program and one word with the number
    static constexpr int argumentCount = 2;
    if (argc != argumentCount) {
        std::cerr << "Usage: percent NUMBER\n";
        return 1;
    }
    const std::string word = argv[1];

    // std::stoi throws when the word does not start with a number
    try {
        const int percentage = std::stoi(word);
        std::cout << "Percentage: " << percentage << '\n';
    } catch (const std::exception &error) {
        // what() gives the text that came with the exception
        std::cerr << "Not possible: " << error.what() << '\n';
        return 1;
    }
}
