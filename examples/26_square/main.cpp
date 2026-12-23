#include <iostream>

#include "include/Limits.h"
#include "include/Square.h"

int main()
{
    // the number to square, fixed when the program is built
    constexpr int NUMBER = 5;

    std::cout << NUMBER << " squared is " << square::getSquare(NUMBER) << "\n";
    std::cout << "The largest number allowed is " << MAXIMUM_NUMBER << "\n";
}
