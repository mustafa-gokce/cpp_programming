#include <iostream>

int main()
{
    // the last number that belongs to the sum
    static constexpr int maximumNumber = 5;

    // <= runs a round for the last number too
    int sum = 0;
    for (int number = 1; number <= maximumNumber; ++number) {
        sum += number;
    }
    std::cout << "Sum from 1 to " << maximumNumber << ": " << sum << "\n";
}
