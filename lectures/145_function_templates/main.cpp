#include <iostream>
#include <string>

#include "include/Larger.h"

int main()
{
    // the arguments give the type: int, then double
    std::cout << larger::Larger::getLarger(3, 7) << '\n';
    std::cout << larger::Larger::getLarger(4.5, 2.5) << '\n';

    // two texts of the type std::string
    const std::string first = "pear";
    const std::string second = "apple";
    std::cout << larger::Larger::getLarger(first, second) << '\n';
}
