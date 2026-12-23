#include <iostream>

#include "Square.h"

int main()
{
    // call the function and compare the result with the expected value
    if (square::getSquare(3) != 9) {
        std::cerr << "The square of 3 is wrong\n";
        return 1;
    }

    // a negative number has a positive square
    if (square::getSquare(-4) != 16) {
        std::cerr << "The square of -4 is wrong\n";
        return 1;
    }

    std::cout << "All checks passed\n";
}
