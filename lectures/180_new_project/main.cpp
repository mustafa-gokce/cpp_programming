#include <iostream>

#include "include/PracticeGoal.h"

int main()
{
    // the goal of this week is one hour, in minutes
    static constexpr int weeklyGoal = 60;
    my_project::PracticeGoal::PracticeGoal goal(weeklyGoal);

    // ask for the minutes of one session
    int minutes = 0;
    std::cout << "Minutes practised: ";

    // the answer must be a number
    if (!(std::cin >> minutes)) {
        std::cerr << "Not a number\n";
        return 1;
    }

    // the goal must accept the minutes
    if (!goal.addMinutes(minutes)) {
        std::cerr << "Minutes must be above zero\n";
        return 1;
    }

    // show what is left of the goal
    std::cout << "Minutes left: " << goal.getMinutesLeft() << '\n';
}
