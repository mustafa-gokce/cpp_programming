#include <iostream>

int main()
{
    // the prices of the shopping, in cents
    const int breadPrice = 120;
    const int cheesePrice = 250;
    const int applePrice = 80;

    // add one price after the other and show each new total
    int total = breadPrice;
    std::cout << "Total: " << total << " cents\n";
    total += cheesePrice;
    std::cout << "Total: " << total << " cents\n";
    total += applePrice;
    std::cout << "Total: " << total << " cents\n";
}
