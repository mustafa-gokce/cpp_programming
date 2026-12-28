#ifndef THREAD_POOL_THREAD_POOL_H
#define THREAD_POOL_THREAD_POOL_H

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <vector>

namespace thread_pool::ThreadPool {

class ThreadPool final
{
public:
    /*
     * Fixed number of worker threads that run the tasks of a queue.
     * The workers keep the address of the pool, so it is neither copied nor moved.
     */
    explicit ThreadPool(std::size_t workerCount);

    /*
     * Let the workers finish all tasks and wait until all of them have ended.
     */
    ~ThreadPool();

    // delete copy constructor and copy assignment operator
    ThreadPool(const ThreadPool &) = delete;
    ThreadPool &operator=(const ThreadPool &) = delete;

    // delete move constructor and move assignment operator
    ThreadPool(ThreadPool &&) = delete;
    ThreadPool &operator=(ThreadPool &&) = delete;

public:
    /*
     * Add a task to the queue, one of the workers runs it.
     */
    void addTask(const std::function<void()> &task);

private:
    /*
     * Take the oldest task out of the queue, and sleep while there is none.
     * A pool that ends and has no task left gives no value.
     */
    [[nodiscard]] std::optional<std::function<void()>> takeTask();

    /*
     * Run tasks until the pool ends, and say when the worker starts and ends.
     */
    void runWorker(std::size_t number);

private:
    std::mutex mutex;                        // protects tasks and stopping
    std::condition_variable condition;       // wakes the sleeping workers
    std::vector<std::thread> workers;        // one thread for each worker
    std::queue<std::function<void()>> tasks; // tasks that wait for a worker
    bool stopping;                           // true when the pool ends
};

} // namespace thread_pool::ThreadPool

#endif // THREAD_POOL_THREAD_POOL_H
