#include <iostream>

int main()
{
    // the last number that belongs to the sum
    constexpr int MAXIMUM_NUMBER = 5;

    // wrong on purpose: this loop has a mistake that we look for
    int sum = 0;
    for (int number = 1; number < MAXIMUM_NUMBER; ++number) {
        sum += number;
    }
    std::cout << "Sum from 1 to " << MAXIMUM_NUMBER << ": " << sum << "\n";
}
