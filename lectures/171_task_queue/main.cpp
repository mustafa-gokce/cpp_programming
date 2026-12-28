#include <functional>
#include <iostream>
#include <queue>
#include <string>

int main()
{
    // declared before the queue, so it lives longer than the tasks
    int finishedCount = 0;

    // a task takes nothing and returns nothing, so one type can hold different lambdas
    std::queue<std::function<void()>> tasks;

    // the first task needs nothing from outside
    tasks.push([]() { std::cout << "clean the cache\n"; });

    // the name ends with this block, so the task keeps its own copy
    {
        const std::string fileName = "report.txt";
        tasks.push([fileName]() { std::cout << "save " << fileName << '\n'; });
    }

    // a reference is safe here, the counter still exists when the task runs
    tasks.push([&finishedCount]() { std::cout << finishedCount << " tasks finished\n"; });

    // the task that came in first runs first
    while (!tasks.empty()) {
        const std::function<void()> task = tasks.front();
        tasks.pop();
        task();
        ++finishedCount;
    }
}
