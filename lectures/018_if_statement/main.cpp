#include <iostream>

int main()
{
    // the money we have and the price of what we want, in cents
    const int budget = 500;
    const int price = 450;

    // the lines between the braces run only when the condition is true
    if (budget < price) {
        std::cout << "Warning: not enough money\n";
        std::cout << "Missing: " << price - budget << " cents\n";
    }

    // this line stands after the block, so it runs for every budget
    std::cout << "Price: " << price << " cents\n";
}
