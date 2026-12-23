#include <iostream>

#include "Square.h"

int main()
{
    // result must be the expected value, the function is called and compared
    if (square::getSquare(3) != 9) {
        std::cerr << "The square of 3 is wrong\n";
        return 1;
    }

    // the square of a negative number must be positive
    if (square::getSquare(-4) != 16) {
        std::cerr << "The square of -4 is wrong\n";
        return 1;
    }

    // the program comes here only when no check has failed
    std::cout << "All checks passed\n";
}
