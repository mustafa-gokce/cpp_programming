#ifndef THREAD_POOL_THREAD_POOL_H
#define THREAD_POOL_THREAD_POOL_H

#include <cstddef>
#include <thread>
#include <vector>

namespace thread_pool::ThreadPool {

class ThreadPool final
{
public:
    /*
     * Fixed number of worker threads, the pool waits for them at its end.
     * The workers keep the address of the pool, so it is neither copied nor moved.
     */
    explicit ThreadPool(std::size_t workerCount);

    /*
     * Wait until every worker has ended.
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
     * Say when a worker starts and ends.
     */
    void runWorker(std::size_t number);

private:
    std::vector<std::thread> workers; // one thread for each worker
};

} // namespace thread_pool::ThreadPool

#endif // THREAD_POOL_THREAD_POOL_H
