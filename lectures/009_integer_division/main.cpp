#include <iostream>

int main()
{
    std::cout << "10 - 4 = " << 10 - 4 << "\n";
    std::cout << "2 + 3 * 4 = " << 2 + 3 * 4 << "\n";
    std::cout << "(2 + 3) * 4 = " << (2 + 3) * 4 << "\n";
    std::cout << "7 / 2 = " << 7 / 2 << "\n";
    std::cout << "7 % 2 = " << 7 % 2 << "\n";

    int duration = 135;
    int hours = duration / 60;
    int minutes = duration % 60;

    std::cout << duration << " minutes are ";
    std::cout << hours << " hours and " << minutes << " minutes.\n";
}
