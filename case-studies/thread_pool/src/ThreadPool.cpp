#include "../include/ThreadPool.h"

#include <algorithm>
#include <iostream>
#include <string>

namespace thread_pool::ThreadPool {

ThreadPool::ThreadPool(const std::size_t workerCount)
{
    // start the workers, each one gets its own number
    for (std::size_t number = 1; number <= workerCount; ++number) {
        // the lambda captures this, so it can call a member function of this pool
        const auto work = [this, number]() { this->runWorker(number); };

        // a new thread starts at once and runs the lambda
        this->workers.push_back(std::thread(work));
    }
}

ThreadPool::~ThreadPool()
{
    // join every worker, its object must not end while it can be joined
    std::for_each(this->workers.begin(), this->workers.end(), [](std::thread &worker) {
        worker.join();
    });
}

void ThreadPool::runWorker(const std::size_t number)
{
    // send each line as one text, several pieces could mix with the other threads
    const std::string name = "worker " + std::to_string(number);
    std::cout << name + " starts\n";
    std::cout << name + " ends\n";
}

} // namespace thread_pool::ThreadPool
