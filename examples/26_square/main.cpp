#include <iostream>

#include "Square.h"

int main()
{
    // the number to square, fixed when the program is built
    constexpr int NUMBER = 5;

    std::cout << NUMBER << " squared is " << getSquare(NUMBER) << "\n";
}
