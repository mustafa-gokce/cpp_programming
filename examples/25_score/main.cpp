#include <iostream>

/*
 * Add points to a score.
 */
void addPoints(int &score, int points);

int main()
{
    // the score starts at zero, one coin is worth ten points
    int score = 0;
    constexpr int COIN_POINTS = 10;

    addPoints(score, COIN_POINTS);
    std::cout << "Score: " << score << "\n";
}

void addPoints(int &score, const int points)
{
    // add the points and show the score inside the function
    score += points;
    std::cout << "Inside addPoints: " << score << "\n";
}
