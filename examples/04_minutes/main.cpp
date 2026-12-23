#include <iostream>

int main()
{
    std::cout << "10 - 4 = " << 10 - 4 << "\n";
    std::cout << "2 + 3 * 4 = " << 2 + 3 * 4 << "\n";
    std::cout << "(2 + 3) * 4 = " << (2 + 3) * 4 << "\n";
    std::cout << "7 / 2 = " << 7 / 2 << "\n";
    std::cout << "7 % 2 = " << 7 % 2 << "\n";

    const int duration = 135;
    const int hours = duration / 60;
    const int minutes = duration % 60;

    std::cout << duration << " minutes are ";
    std::cout << hours << " hours and " << minutes << " minutes.\n";
}
