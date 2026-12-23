#include <iostream>

int main()
{
    // the numbers that the program works with, each with a name
    constexpr int DAY_COUNT = 7;
    constexpr int MAXIMUM_STEPS = 100000;
    constexpr int GOAL_STEPS = 10000;

    // a sum and a count start with 0: nothing is added or counted yet
    int sum = 0;
    int goalDayCount = 0;

    // the best day and its steps, the first round fills both
    int bestDay = 0;
    int bestSteps = 0;

    // one round for each day: ask, check and collect
    for (int day = 1; day <= DAY_COUNT; ++day) {
        // a wrong input ends the program, so it never counts
        int steps = 0;
        std::cout << "Steps on day " << day << ": ";
        if (!(std::cin >> steps) || steps < 0 || steps > MAXIMUM_STEPS) {
            std::cerr << "I need steps from 0 to " << MAXIMUM_STEPS << "\n";
            return 1;
        }

        // add the steps of this day to the sum
        sum += steps;

        // day 1 is the best so far, a later day only with more steps
        if (day == 1 || steps > bestSteps) {
            bestDay = day;
            bestSteps = steps;
        }

        // count the days that reach the goal
        if (steps >= GOAL_STEPS) {
            ++goalDayCount;
        }
    }

    // the results
    std::cout << "Sum: " << sum << " steps\n";
    std::cout << "Best day: day " << bestDay << " with " << bestSteps << " steps\n";
    std::cout << "Days with at least " << GOAL_STEPS << " steps: " << goalDayCount << "\n";
}
