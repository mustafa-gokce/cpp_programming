#include <iostream>

int main()
{
    // the money we have and the price of what we want, in cents
    const int budget = 500;
    const int price = 450;

    // a comparison is a question, and a bool keeps its answer: true or false
    const bool enough = budget >= price;
    const bool tooLittle = budget < price;
    const bool moneyLeft = budget > price;
    const bool noMoneyLeft = budget <= price;

    // one = gives a name its value, two == ask whether two values are equal
    const bool sameAmount = budget == price;
    const bool differentAmount = budget != price;

    // without std::boolalpha we would see 1 for true and 0 for false
    std::cout << std::boolalpha;
    std::cout << "Enough: " << enough << "\n";
    std::cout << "Too little: " << tooLittle << "\n";
    std::cout << "Money left: " << moneyLeft << "\n";
    std::cout << "No money left: " << noMoneyLeft << "\n";
    std::cout << "Same amount: " << sameAmount << "\n";
    std::cout << "Different amount: " << differentAmount << "\n";
}
