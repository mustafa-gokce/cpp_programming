#include <iostream>

#include "include/Song.h"

int main()
{
    // two objects of one type
    const song::Song::Song first{"Morning Rain", 65};
    const song::Song::Song second{"Long Road", 200};

    // the dot reads one member of an object
    std::cout << first.title << ", " << song::Song::getLengthText(first) << "\n";
    std::cout << second.title << ", " << song::Song::getLengthText(second) << "\n";
}
