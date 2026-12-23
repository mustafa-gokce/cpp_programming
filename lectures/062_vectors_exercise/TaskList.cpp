#include "TaskList.h"

#include <cstddef>

namespace todo {

void addTask(std::vector<std::string> &tasks, const std::string &text)
{
    tasks.push_back(text);
}

bool isTaskNumber(const std::vector<std::string> &tasks, const int number)
{
    // people count from 1, and a negative number is never converted
    return number >= 1 && static_cast<std::size_t>(number) <= tasks.size();
}

bool markDone(std::vector<std::string> &tasks, const int number)
{
    // number must belong to a task
    if (!isTaskNumber(tasks, number)) {
        return false;
    }

    // task 1 stands at index 0
    const std::size_t index = static_cast<std::size_t>(number) - 1;
    const std::string mark = " (done)";

    // task must be open, find sees a mark that is there already
    if (tasks[index].find(mark) != std::string::npos) {
        return false;
    }

    // put the mark behind the text
    tasks[index] += mark;

    // the task was open and has its mark
    return true;
}

} // namespace todo
