#include <iostream>
#include <string>

/*
 * Print one line of stars with the given length.
 */
void printLine(const int length)
{
    // one star in each round, then the line ends
    for (int star = 1; star <= length; ++star) {
        std::cout << "*";
    }
    std::cout << "\n";
}

/*
 * Print a title between two lines of stars.
 */
void printTitle(const std::string text)
{
    // the lines above and below a title have the same length
    constexpr int TITLE_LENGTH = 20;

    printLine(TITLE_LENGTH);
    std::cout << text << "\n";
    printLine(TITLE_LENGTH);
}

int main()
{
    // the short line at the end of the menu
    constexpr int END_LENGTH = 10;

    // one call for each title, each with its own text
    printTitle("Snack bar");
    std::cout << "Tea:  2 euros\n";
    std::cout << "Cake: 3 euros\n";
    printTitle("Drinks");
    std::cout << "Water: 1 euro\n";

    // a shorter line closes the menu
    printLine(END_LENGTH);
}
