#include <iostream>
#include <string>

int main()
{
    // say how the person can stop
    std::cout << "Type lines, quit ends the program\n";

    // one round for each line, until the input ends
    int lineCount = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        // the word quit leaves the loop at once and is not counted
        if (line == "quit") {
            break;
        }

        // count the line and repeat it
        ++lineCount;
        std::cout << lineCount << ": " << line << "\n";
    }

    // both ways out of the loop arrive here
    std::cout << "Lines: " << lineCount << "\n";
}
