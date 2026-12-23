#include <iostream>

int main()
{
    int personCount = 6;
    double factor = static_cast<double>(personCount) / 4;
    std::cout << "Factor: " << factor << "\n";
    std::cout << "Flour: " << 500 * factor << " grams\n";
    std::cout << "Eggs: " << 3 * factor << "\n";
}
