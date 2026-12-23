#include <iostream>

int main()
{
    // the rules of the game, each number with a name
    constexpr int SECRET_NUMBER = 42;
    constexpr int MINIMUM_NUMBER = 1;
    constexpr int MAXIMUM_NUMBER = 100;
    constexpr int MAXIMUM_TRIES = 5;

    // tell the player the rules
    std::cout << "Guess my number from " << MINIMUM_NUMBER << " to " << MAXIMUM_NUMBER << "\n";
    std::cout << "Tries: " << MAXIMUM_TRIES << "\n";

    // one round for each try, until the number is found
    bool found = false;
    for (int tryNumber = 1; tryNumber <= MAXIMUM_TRIES; ++tryNumber) {
        // a wrong input ends the game, so it is never compared
        int guess = 0;
        std::cout << "Try " << tryNumber << ": ";
        if (!(std::cin >> guess) || guess < MINIMUM_NUMBER || guess > MAXIMUM_NUMBER) {
            std::cerr << "I need a number from " << MINIMUM_NUMBER << " to " << MAXIMUM_NUMBER
                      << "\n";
            return 1;
        }

        // the right number leaves the loop at once
        if (guess == SECRET_NUMBER) {
            found = true;
            break;
        }

        // a wrong guess gets a hint: which way to go
        if (guess < SECRET_NUMBER) {
            std::cout << "My number is larger\n";
        } else {
            std::cout << "My number is smaller\n";
        }
    }

    // both ways out of the loop arrive here
    if (found) {
        std::cout << "You found it!\n";
    } else {
        std::cout << "No tries left, my number was " << SECRET_NUMBER << "\n";
    }
}
