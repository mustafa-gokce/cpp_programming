#include <iostream>

#include "include/Date.h"

int main()
{
    // the day of the next meeting
    const date::Date::Date meeting{2027, 1, 5};

    // the date goes to std::cout like a number or a text
    std::cout << "Next meeting: " << meeting << '\n';
}
