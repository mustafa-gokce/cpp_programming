#ifndef TODO_TASK_LIST_H
#define TODO_TASK_LIST_H

#include <string>
#include <vector>

namespace todo {

/*
 * Add a task at the end of the list.
 */
void addTask(std::vector<std::string> &tasks, const std::string &text);

/*
 * Get whether the list has a task with this number, the first one has the number 1.
 */
[[nodiscard]] bool isTaskNumber(const std::vector<std::string> &tasks, int number);

/*
 * Mark the task with this number as done and get whether the mark is new.
 * A number without a task and a task that is done already change nothing.
 */
[[nodiscard]] bool markDone(std::vector<std::string> &tasks, int number);

} // namespace todo

#endif // TODO_TASK_LIST_H
