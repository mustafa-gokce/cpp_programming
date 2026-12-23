#include <iostream>

int main()
{
    const int personCount = 6;
    const double factor = static_cast<double>(personCount) / 4;
    std::cout << "Factor: " << factor << "\n";
    std::cout << "Flour: " << 500 * factor << " grams\n";
    std::cout << "Eggs: " << 3 * factor << "\n";
}
