#include <iostream>

int main()
{
    // the age in years and in days, leap years are not counted
    const int years = 20;
    const int days = years * 365;

    // show both values, each in its own sentence
    std::cout << "Sam is " << years << " years old.\n";
    std::cout << "That is about " << days << " days.\n";
}
