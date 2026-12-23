#include <iostream>

int main()
{
    // start values, the person types the real ones
    int price = 0;
    int monthlyAmount = 0;

    // price must be from 1 to 10000 euros, so the savings always fit into an int
    std::cout << "Type the price of the bicycle in euros: ";
    if (!(std::cin >> price) || price < 1 || price > 10000) {
        std::cerr << "I need a price from 1 to 10000\n";
        return 1;
    }

    // amount must be from 1 to 10000 euros, with 0 the loop would never reach the price
    std::cout << "Type the euros you save each month: ";
    if (!(std::cin >> monthlyAmount) || monthlyAmount < 1 || monthlyAmount > 10000) {
        std::cerr << "I need an amount from 1 to 10000\n";
        return 1;
    }

    // the start of the loop: no money saved and no month counted
    int savings = 0;
    int monthCount = 0;

    // the block repeats while the money is not enough
    while (savings < price) {
        // the step: one month more, so the savings grow towards the price
        savings += monthlyAmount;
        ++monthCount;
        std::cout << "Month " << monthCount << ": " << savings << " euros\n";
    }

    // the result
    std::cout << "Months to save: " << monthCount << "\n";
}
