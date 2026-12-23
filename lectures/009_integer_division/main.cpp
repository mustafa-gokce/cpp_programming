#include <iostream>

int main()
{
    // show each sign of arithmetic with a small example
    std::cout << "10 - 4 = " << 10 - 4 << "\n";
    std::cout << "2 + 3 * 4 = " << 2 + 3 * 4 << "\n";
    std::cout << "(2 + 3) * 4 = " << (2 + 3) * 4 << "\n";
    std::cout << "7 / 2 = " << 7 / 2 << "\n";
    std::cout << "7 % 2 = " << 7 % 2 << "\n";

    // split the minutes into full hours and the rest
    const int duration = 135;
    const int hours = duration / 60;
    const int minutes = duration % 60;

    // show the parts in one sentence
    std::cout << duration << " minutes are ";
    std::cout << hours << " hours and " << minutes << " minutes.\n";
}
