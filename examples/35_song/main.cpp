#include <iostream>

#include "include/Song.h"

int main()
{
    // two objects of one type
    const song::Song first{"Morning Rain", 65};
    const song::Song second{"Long Road", 200};

    std::cout << first.title << ", " << song::getLengthText(first) << "\n";
    std::cout << second.title << ", " << song::getLengthText(second) << "\n";
}
