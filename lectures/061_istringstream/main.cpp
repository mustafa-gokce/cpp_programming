#include <iostream>
#include <sstream>
#include <string>

int main()
{
    // say which commands the program knows
    std::cout << "Commands: add NUMBER NUMBER, say TEXT, quit\n";

    // one round for each line, until quit or the input ends
    std::string line;
    while (std::getline(std::cin, line) && line != "quit") {
        // read from the line as from the keyboard, the first word is the command
        std::istringstream words(line);
        std::string command;
        words >> command;

        // the command says what the rest of the line must be
        if (command == "add") {
            // two numbers must be there, and nothing after them
            double first = 0;
            double second = 0;
            std::string extra;
            if (words >> first >> second && !(words >> extra)) {
                std::cout << first + second << "\n";
            } else {
                std::cerr << "add needs two numbers\n";
            }
        }

        // the rest of the line is one text, without the blanks before it
        else if (command == "say") {
            std::string text;
            if (std::getline(words >> std::ws, text)) {
                std::cout << text << "\n";
            } else {
                std::cerr << "say needs a text\n";
            }
        } else {
            std::cerr << "I know add, say and quit\n";
        }
    }
}
