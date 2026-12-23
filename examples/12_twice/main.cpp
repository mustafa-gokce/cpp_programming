#include <iostream>

int main()
{
    // a start value, the person types the real one
    int number = 0;

    // ask on the screen, the answer is typed in the same line
    std::cout << "Type a whole number: ";

    // check first: ! turns the condition around, so this runs when no number can be read
    if (!(std::cin >> number)) {
        std::cerr << "I cannot read that as a number\n";
        return 1;
    }

    // the work needs no else: the program comes here only with a number
    std::cout << "Twice: " << number * 2 << "\n";
}
