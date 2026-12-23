#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

/*
 * Add a task at the end of the list.
 */
void addTask(std::vector<std::string> &tasks, const std::string &text);

/*
 * Print every task with its number.
 */
void showTasks(const std::vector<std::string> &tasks);

/*
 * Mark the task with this number as done.
 */
void markDone(std::vector<std::string> &tasks, int number);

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

        // each command has its own function
        if (command == "add") {
            // the rest of the line is the text of the task
            std::string text;
            if (std::getline(words >> std::ws, text)) {
                addTask(tasks, text);
            } else {
                std::cerr << "add needs a text\n";
            }
        } else if (command == "done") {
            // one number must be there, and nothing after it
            int number = 0;
            std::string extra;
            if (words >> number && !(words >> extra)) {
                markDone(tasks, number);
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

void addTask(std::vector<std::string> &tasks, const std::string &text)
{
    tasks.push_back(text);
}

void showTasks(const std::vector<std::string> &tasks)
{
    // say so when there is nothing to print
    if (tasks.empty()) {
        std::cout << "The list is empty\n";
        return;
    }

    // people count from 1, the list counts from 0
    for (std::size_t index = 0; index < tasks.size(); ++index) {
        std::cout << index + 1 << ". " << tasks[index] << "\n";
    }
}

void markDone(std::vector<std::string> &tasks, const int number)
{
    // refuse a number that is not in the list
    if (number < 1 || static_cast<std::size_t>(number) > tasks.size()) {
        std::cerr << "There is no task " << number << "\n";
        return;
    }

    // task 1 stands at index 0
    const std::size_t index = static_cast<std::size_t>(number) - 1;
    const std::string mark = " (done)";

    // find sees a mark that is there already
    if (tasks[index].find(mark) != std::string::npos) {
        std::cerr << "Task " << number << " is done already\n";
        return;
    }
    tasks[index] += mark;
}
