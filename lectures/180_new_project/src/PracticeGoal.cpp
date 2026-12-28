#include "../include/PracticeGoal.h"

#include <algorithm>

namespace my_project::PracticeGoal {

PracticeGoal::PracticeGoal(const int goal)
    : minutesLeft(std::max(goal, 0))
{}

bool PracticeGoal::addMinutes(const int minutes)
{
    // minutes must be above zero
    if (minutes <= 0) {
        return false;
    }

    // nothing is left after the goal, so the value stops at zero
    this->minutesLeft = std::max(this->minutesLeft - minutes, 0);

    // the minutes are counted
    return true;
}

int PracticeGoal::getMinutesLeft() const
{
    // expose the minutes that are left
    return this->minutesLeft;
}

} // namespace my_project::PracticeGoal
