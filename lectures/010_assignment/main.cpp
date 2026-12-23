#include <iostream>

int main()
{
    int total = 0;
    int price = 120;
    total = total + price;
    std::cout << "Total: " << total << " cents\n";

    price = 250;
    total = total + price;
    std::cout << "Total: " << total << " cents\n";

    price = 80;
    total += price;
    std::cout << "Total: " << total << " cents\n";
}
