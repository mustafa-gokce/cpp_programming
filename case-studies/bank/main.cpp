#include <iostream>
#include <string>

#include "include/Terminal.h"

int main()
{
    // say what the program is
    std::cout << "Simple bank\n";

    // one answer for each line, until quit or the input ends
    bank::Terminal::Terminal terminal;
    std::string line;
    while (std::getline(std::cin, line) && line != "quit") {
        std::cout << terminal.execute(line) << "\n";
    }
}
