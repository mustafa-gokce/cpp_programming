#include <iostream>

/*
 * Add points to a score.
 */
void addPoints(int &score, int points);

int main()
{
    // the score starts at zero, one coin is worth ten points
    int score = 0;
    static constexpr int coinPoints = 10;

    // the function changes the score of main itself
    addPoints(score, coinPoints);
    std::cout << "Score: " << score << "\n";
}

void addPoints(int &score, const int points)
{
    // add the points and show the score inside the function
    score += points;
    std::cout << "Inside addPoints: " << score << "\n";
}
