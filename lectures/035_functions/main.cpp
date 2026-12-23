#include <iostream>

/*
 * Print one line of stars.
 */
void printLine()
{
    std::cout << "********************\n";
}

int main()
{
    // a line of stars around each part of the menu
    printLine();
    std::cout << "Snack bar\n";
    printLine();
    std::cout << "Tea:  2 euros\n";
    std::cout << "Cake: 3 euros\n";
    printLine();
}
