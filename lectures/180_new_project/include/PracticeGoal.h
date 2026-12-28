#ifndef MY_PROJECT_PRACTICE_GOAL_H
#define MY_PROJECT_PRACTICE_GOAL_H

namespace my_project::PracticeGoal {

class PracticeGoal final
{
public:
    /*
     * Practice goal in minutes.
     * A negative goal becomes zero.
     */
    explicit PracticeGoal(int goal);

public:
    /*
     * Count the minutes of one session and get whether they were counted.
     * Only minutes above zero count.
     */
    [[nodiscard]] bool addMinutes(int minutes);

    /*
     * Get the minutes that are left until the goal.
     */
    [[nodiscard]] int getMinutesLeft() const;

private:
    int minutesLeft; // minutes to practise until the goal
};

} // namespace my_project::PracticeGoal

#endif // MY_PROJECT_PRACTICE_GOAL_H
