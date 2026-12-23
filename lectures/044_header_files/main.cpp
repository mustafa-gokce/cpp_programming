#include <iostream>

#include "include/Limits.h"
#include "include/Square.h"

int main()
{
    // the number to square, fixed when the program is built
    static constexpr int number = 5;

    // the calculation stands in Square.cpp, here we only print
    std::cout << number << " squared is " << square::getSquare(number) << "\n";
    std::cout << "The largest number allowed is " << MAXIMUM_NUMBER << "\n";
}
