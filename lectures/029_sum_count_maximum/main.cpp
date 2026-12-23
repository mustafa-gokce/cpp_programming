#include <iostream>

int main()
{
    // more than 100000 steps on one day must be a typing mistake
    static constexpr int dayCount = 7;
    static constexpr int maximumSteps = 100000;
    static constexpr int goalSteps = 10000;

    // a sum and a count start with 0: nothing is added or counted yet
    int sum = 0;
    int goalDayCount = 0;

    // the best day and its steps, the first round fills both
    int bestDay = 0;
    int bestSteps = 0;

    // one round for each day: ask, check and collect
    for (int day = 1; day <= dayCount; ++day) {
        // steps must be in the range, a wrong input ends the program and never counts
        int steps = 0;
        std::cout << "Steps on day " << day << ": ";
        if (!(std::cin >> steps) || steps < 0 || steps > maximumSteps) {
            std::cerr << "I need steps from 0 to " << maximumSteps << "\n";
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
        if (steps >= goalSteps) {
            ++goalDayCount;
        }
    }

    // the results
    std::cout << "Sum: " << sum << " steps\n";
    std::cout << "Best day: day " << bestDay << " with " << bestSteps << " steps\n";
    std::cout << "Days with at least " << goalSteps << " steps: " << goalDayCount << "\n";
}
