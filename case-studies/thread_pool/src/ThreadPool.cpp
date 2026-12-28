#include "../include/ThreadPool.h"

#include <algorithm>

namespace thread_pool::ThreadPool {

ThreadPool::ThreadPool(const std::size_t workerCount)
    : busyCount(0)
    , stopping(false)
{
    // start the workers
    for (std::size_t worker = 0; worker < workerCount; ++worker) {
        // the lambda captures this, so it can call a member function of this pool
        const auto work = [this]() { this->runWorker(); };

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

void ThreadPool::waitForTasks()
{
    // an empty queue is not enough, a worker may still run a task
    std::unique_lock<std::mutex> lock(this->mutex);
    const auto isDone = [this]() { return this->tasks.empty() && this->busyCount == 0; };
    this->taskFinished.wait(lock, isDone);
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

    // count under the same lock, so the task is never missing from both places at once
    ++this->busyCount;

    // expose the task, the end of this function unlocks the mutex
    return task;
}

void ThreadPool::finishTask()
{
    // count down under the lock, the end of this block unlocks it
    {
        const std::lock_guard<std::mutex> guard(this->mutex);
        --this->busyCount;
    }

    // every waiting thread has to check again
    this->taskFinished.notify_all();
}

void ThreadPool::runWorker()
{
    // run one task after the other
    while (true) {
        // task must exist, no value means that all work is done
        const std::optional<std::function<void()>> task = this->takeTask();
        if (!task.has_value()) {
            break;
        }

        // the lock is free here, so the other workers can take tasks
        task.value()();
        this->finishTask();
    }
}

} // namespace thread_pool::ThreadPool
