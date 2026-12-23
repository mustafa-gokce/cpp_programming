#include <iostream>

int main()
{
    // the recipe is for four people, the factor says how much more we need
    const int personCount = 6;
    const double factor = static_cast<double>(personCount) / 4;

    // show the factor and the new amounts
    std::cout << "Factor: " << factor << "\n";
    std::cout << "Flour: " << 500 * factor << " grams\n";
    std::cout << "Eggs: " << 3 * factor << "\n";
}
