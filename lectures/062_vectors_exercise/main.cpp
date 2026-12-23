#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "TaskList.h"

/*
 * Print every task with its number.
 */
void showTasks(const std::vector<std::string> &tasks);

/*
 * Mark the task with this number as done, or tell the user why that is not possible.
 */
void finishTask(std::vector<std::string> &tasks, int number);

int main()
{
    // say which commands the program knows
    std::cout << "Commands: add TEXT, done NUMBER, show, quit\n";

    // the list starts empty and grows with every add
    std::vector<std::string> tasks;

    // one round for each line, until quit or the input ends
    std::string line;
    while (std::getline(std::cin, line) && line != "quit") {
        // the first word of the line is the command
        std::istringstream words(line);
        std::string command;
        words >> command;

        // each command has its own function, show must be the whole line
        if (command == "add") {
            // the rest of the line is the text of the task
            std::string text;
            if (std::getline(words >> std::ws, text)) {
                todo::addTask(tasks, text);
            } else {
                std::cerr << "add needs a text\n";
            }
        }

        // one number must be there, and nothing after it
        else if (command == "done") {
            int number = 0;
            std::string extra;
            if (words >> number && !(words >> extra)) {
                finishTask(tasks, number);
            } else {
                std::cerr << "done needs one number\n";
            }
        } else if (line == "show") {
            showTasks(tasks);
        } else {
            std::cerr << "I know add, done, show and quit\n";
        }
    }
}

void showTasks(const std::vector<std::string> &tasks)
{
    // list must not be empty, otherwise there is nothing to print
    if (tasks.empty()) {
        std::cout << "The list is empty\n";
        return;
    }

    // people count from 1, the list counts from 0
    for (std::size_t index = 0; index < tasks.size(); ++index) {
        std::cout << index + 1 << ". " << tasks[index] << "\n";
    }
}

void finishTask(std::vector<std::string> &tasks, const int number)
{
    // number must belong to a task
    if (!todo::isTaskNumber(tasks, number)) {
        std::cerr << "There is no task " << number << "\n";
        return;
    }

    // mark the task, a second mark is refused
    if (!todo::markDone(tasks, number)) {
        std::cerr << "Task " << number << " is done already\n";
    }
}
