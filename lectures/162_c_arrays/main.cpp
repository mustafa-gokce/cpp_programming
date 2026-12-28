#include <array>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

#include "include/Sum.h"

int main()
{
    // a C array has no size() and cannot be copied with =
    static constexpr int points[arrays::Sum::POINT_COUNT] = {12, 7, 9};

    // a std::array has a fixed size too, and it knows that size
    static constexpr std::array<int, arrays::Sum::POINT_COUNT> fixedPoints{12, 7, 9};

    // a std::vector is for a number of elements that can change
    const std::vector<int> listPoints{12, 7, 9};

    // a C text ends with a zero, name holds the address of its first character
    const char *name = "Ada";

    // turn it into a std::string at once, or read it through a std::string_view
    const std::string nameAsString(name);

    // std::size counts a C array only where the array itself is visible
    std::cout << "C array: " << arrays::Sum::getSum(points, std::size(points)) << '\n';

    // the other two are passed as one object
    std::cout << "std::array: " << arrays::Sum::getSum(fixedPoints) << '\n';
    std::cout << "std::vector: " << arrays::Sum::getSum(listPoints) << '\n';

    // the zero only marks the end, so size() does not count it
    std::cout << nameAsString << " has " << nameAsString.size() << " characters\n";
}
