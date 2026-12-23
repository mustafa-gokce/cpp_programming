#include <iostream>

int main()
{
    // the points that the players share
    constexpr int POINTS = 100;

    // a text or a negative number is refused
    int players = 0;
    std::cout << "Players: ";
    if (!(std::cin >> players) || players < 0) {
        std::cerr << "I need a number of players\n";
        return 1;
    }

    // wrong on purpose: zero is not refused, and nobody can divide by it
    const int share = POINTS / players;
    std::cout << "Points for each: " << share << "\n";
}
