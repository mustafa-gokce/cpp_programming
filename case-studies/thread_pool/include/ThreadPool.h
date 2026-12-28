#ifndef THREAD_POOL_THREAD_POOL_H
#define THREAD_POOL_THREAD_POOL_H

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <thread>
#include <vector>

namespace thread_pool::ThreadPool {

class ThreadPool final
{
public:
    /*
     * Fixed number of worker threads that sleep until the pool ends.
     * The workers keep the address of the pool, so it is neither copied nor moved.
     */
    explicit ThreadPool(std::size_t workerCount);

    /*
     * Wake every worker and wait until all of them have ended.
     */
    ~ThreadPool();

    // delete copy constructor and copy assignment operator
    ThreadPool(const ThreadPool &) = delete;
    ThreadPool &operator=(const ThreadPool &) = delete;

    // delete move constructor and move assignment operator
    ThreadPool(ThreadPool &&) = delete;
    ThreadPool &operator=(ThreadPool &&) = delete;

private:
    /*
     * Sleep until the pool ends, and say when the worker starts and ends.
     */
    void runWorker(std::size_t number);

private:
    std::mutex mutex;                  // protects stopping
    std::condition_variable condition; // wakes the sleeping workers
    std::vector<std::thread> workers;  // one thread for each worker
    bool stopping;                     // true when the pool ends
};

} // namespace thread_pool::ThreadPool

#endif // THREAD_POOL_THREAD_POOL_H
