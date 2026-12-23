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
        // guess must be a number from 1 to 100, any other input ends the game
        int guess = 0;
        std::cout << "Try " << tryNumber << ": ";
        if (!readGuess(guess, minimumNumber, maximumNumber)) {
            return 1;
        }

        // the right number leaves the loop at once
        if (guess == secretNumber) {
            found = true;
            break;
        }

        // a wrong guess gets a hint
        printHint(guess, secretNumber);
    }

    // both ways out of the loop arrive here
    if (found) {
        std::cout << "You found it!\n";
    } else {
        std::cout << "No tries left, my number was " << secretNumber << "\n";
    }
}

bool readGuess(int &guess, const int minimum, const int maximum)
{
    // guess must be within the limits, a wrong input is reported
    if (!(std::cin >> guess) || guess < minimum || guess > maximum) {
        std::cerr << "I need a number from " << minimum << " to " << maximum << "\n";
        return false;
    }

    // the number lies between the limits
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
