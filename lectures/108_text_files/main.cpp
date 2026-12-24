#include <fstream>
#include <iostream>
#include <string>

int main()
{
    // file must be open, ifstream reads from it
    const std::string fileName = "events.txt";
    std::ifstream file(fileName);
    if (!file) {
        std::cerr << "Cannot open " << fileName << '\n';
        return 1;
    }

    // getline is false when no line is left
    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        std::cout << lineNumber << ": " << line << '\n';
    }

    // the file is there, but it has no line
    if (lineNumber == 0) {
        std::cout << fileName << " is empty\n";
    }
}
