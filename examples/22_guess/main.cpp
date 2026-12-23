#include <iostream>

/*
 * Read one guess and check that it is a number in the range.
 */
[[nodiscard]] bool readGuess(int &guess, int minimum, int maximum);

/*
 * Print whether the secret number is larger or smaller than the guess.
 */
void printHint(int guess, int secret);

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
        // a wrong input ends the game
        int guess = 0;
        std::cout << "Try " << tryNumber << ": ";
        if (!readGuess(guess, MINIMUM_NUMBER, MAXIMUM_NUMBER)) {
            return 1;
        }

        // the right number leaves the loop at once
        if (guess == SECRET_NUMBER) {
            found = true;
            break;
        }

        // a wrong guess gets a hint
        printHint(guess, SECRET_NUMBER);
    }

    // both ways out of the loop arrive here
    if (found) {
        std::cout << "You found it!\n";
    } else {
        std::cout << "No tries left, my number was " << SECRET_NUMBER << "\n";
    }
}

bool readGuess(int &guess, const int minimum, const int maximum)
{
    // a wrong input is reported and never compared
    if (!(std::cin >> guess) || guess < minimum || guess > maximum) {
        std::cerr << "I need a number from " << minimum << " to " << maximum << "\n";
        return false;
    }
    return true;
}

void printHint(const int guess, const int secret)
{
    // the hint says which way to go
    if (guess < secret) {
        std::cout << "My number is larger\n";
    } else {
        std::cout << "My number is smaller\n";
    }
}
