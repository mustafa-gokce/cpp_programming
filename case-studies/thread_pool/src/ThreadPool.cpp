#include "../include/ThreadPool.h"

#include <algorithm>
#include <iostream>
#include <string>

namespace thread_pool::ThreadPool {

ThreadPool::ThreadPool(const std::size_t workerCount)
    : stopping(false)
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
    // set the flag under the lock, the end of this block unlocks it
    {
        const std::lock_guard<std::mutex> guard(this->mutex);
        this->stopping = true;
    }

    // wake all workers, each one has to see the flag
    this->condition.notify_all();

    // join every worker, its object must not end while it can be joined
    std::for_each(this->workers.begin(), this->workers.end(), [](std::thread &worker) {
        worker.join();
    });
}

void ThreadPool::addTask(const std::function<void()> &task)
{
    // change the queue under the lock, the end of this block unlocks it
    {
        const std::lock_guard<std::mutex> guard(this->mutex);
        this->tasks.push(task);
    }

    // one new task needs only one worker
    this->condition.notify_one();
}

std::optional<std::function<void()>> ThreadPool::takeTask()
{
    // sleep until there is a task or the pool ends
    std::unique_lock<std::mutex> lock(this->mutex);
    const auto isAwake = [this]() { return this->stopping || !this->tasks.empty(); };
    this->condition.wait(lock, isAwake);

    // queue must have a task, only a pool that ends wakes a worker without one
    if (this->tasks.empty()) {
        return std::nullopt;
    }

    // take the oldest task out of the queue
    const std::function<void()> task = this->tasks.front();
    this->tasks.pop();

    // expose the task, the end of this function unlocks the mutex
    return task;
}

void ThreadPool::runWorker(const std::size_t number)
{
    // send each line as one text, several pieces could mix with the other threads
    const std::string name = "worker " + std::to_string(number);
    std::cout << name + " starts\n";

    // run one task after the other
    while (true) {
        // task must exist, no value means that all work is done
        const std::optional<std::function<void()>> task = this->takeTask();
        if (!task.has_value()) {
            break;
        }

        // the lock is free here, so the other workers can take tasks
        task.value()();
    }

    // the pool ends, so this worker ends too
    std::cout << name + " ends\n";
}

} // namespace thread_pool::ThreadPool
