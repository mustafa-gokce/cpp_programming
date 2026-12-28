#include <chrono>
#include <cstddef>
#include <iostream>
#include <string>
#include <thread>

#include "include/ThreadPool.h"

int main()
{
    // the pool lives only inside this block
    {
        static constexpr std::size_t workerCount = 4;
        thread_pool::ThreadPool::ThreadPool pool(workerCount);

        // eight tasks for four workers, so some tasks have to wait
        static constexpr int taskCount = 8;
        static constexpr std::chrono::milliseconds workTime = std::chrono::milliseconds(100);
        for (int number = 1; number <= taskCount; ++number) {
            // each task needs its own copy of the number
            const auto task = [number]() {
                // the pause stands for real work
                std::this_thread::sleep_for(workTime);
                std::cout << "task " + std::to_string(number) + " is done\n";
            };
            pool.addTask(task);
        }

        // the block ends while tasks are still waiting
        std::cout << "the pool ends now\n";
    }

    // the destructor has finished all tasks, so this line comes last
    std::cout << "the pool is gone\n";
}
