#include <iostream>

int main()
{
    // the points that the players share
    static constexpr int points = 100;

    // playerCount must be a number that is not negative
    int playerCount = 0;
    std::cout << "Players: ";
    if (!(std::cin >> playerCount) || playerCount < 0) {
        std::cerr << "I need a number of players\n";
        return 1;
    }

    // wrong on purpose: zero is not refused, and nobody can divide by it
    const int share = points / playerCount;
    std::cout << "Points for each: " << share << "\n";
}
