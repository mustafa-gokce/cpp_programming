#include <iostream>

int main()
{
    // a start value, the person types the real one
    int number = 0;

    // ask on the screen, the answer is typed in the same line
    std::cout << "Type a whole number: ";

    // the reading is the condition: it is false when no number can be read
    if (std::cin >> number) {
        std::cout << "Twice: " << number * 2 << "\n";
    } else {
        std::cout << "I cannot read that as a number\n";
    }
}
