#include <chrono>
#include <cstddef>
#include <iostream>
#include <thread>
#include <vector>

#include "include/ThreadPool.h"

int main()
{
    // one element for each result, so no two tasks write to the same one
    static constexpr std::size_t taskCount = 8;
    std::vector<std::size_t> results(taskCount);

    // the pool is created after the results, so it ends before them
    static constexpr std::size_t workerCount = 4;
    thread_pool::ThreadPool::ThreadPool pool(workerCount);

    // eight tasks for four workers, so some tasks have to wait
    static constexpr std::chrono::milliseconds workTime = std::chrono::milliseconds(100);
    for (std::size_t index = 0; index < taskCount; ++index) {
        // each task needs its own copy of the index, and all of them share the results
        const auto task = [index, &results]() {
            // the pause stands for real work
            std::this_thread::sleep_for(workTime);
            const std::size_t number = index + 1;
            results.at(index) = number * number;
        };
        pool.addTask(task);
    }

    // after this call all tasks have written their results
    pool.waitForTasks();

    // print the results in the order of the tasks, it is the same in each run
    for (std::size_t index = 0; index < results.size(); ++index) {
        std::cout << "task " << index + 1 << " gives " << results.at(index) << '\n';
    }
}
