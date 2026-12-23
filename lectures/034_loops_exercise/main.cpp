#include <iostream>

int main()
{
    // the rules of the game, each number with a name
    static constexpr int secretNumber = 42;
    static constexpr int minimumNumber = 1;
    static constexpr int maximumNumber = 100;
    static constexpr int maximumTries = 5;

    // tell the player the rules
    std::cout << "Guess my number from " << minimumNumber << " to " << maximumNumber << "\n";
    std::cout << "Tries: " << maximumTries << "\n";

    // one round for each try, until the number is found
    bool found = false;
    for (int tryNumber = 1; tryNumber <= maximumTries; ++tryNumber) {
        // guess must be a number from 1 to 100, any other input ends the game and is never compared
        int guess = 0;
        std::cout << "Try " << tryNumber << ": ";
        if (!(std::cin >> guess) || guess < minimumNumber || guess > maximumNumber) {
            std::cerr << "I need a number from " << minimumNumber << " to " << maximumNumber
                      << "\n";
            return 1;
        }

        // the right number leaves the loop at once
        if (guess == secretNumber) {
            found = true;
            break;
        }

        // a wrong guess gets a hint: which way to go
        if (guess < secretNumber) {
            std::cout << "My number is larger\n";
        } else {
            std::cout << "My number is smaller\n";
        }
    }

    // both ways out of the loop arrive here
    if (found) {
        std::cout << "You found it!\n";
    } else {
        std::cout << "No tries left, my number was " << secretNumber << "\n";
    }
}
