#include <iostream>

int main()
{
    // the last number of the list, fixed when the program is built
    static constexpr int maximumNumber = 5;

    // say first what the list shows
    std::cout << "Squares from 1 to " << maximumNumber << "\n";

    // <= runs the loop for the last number too
    for (int number = 1; number <= maximumNumber; ++number) {
        // squared means: the number times itself
        const int square = number * number;
        std::cout << number << " squared is " << square << "\n";
    }

    // the list starts at 1, so the last number is also the count
    std::cout << "Squares printed: " << maximumNumber << "\n";
}
