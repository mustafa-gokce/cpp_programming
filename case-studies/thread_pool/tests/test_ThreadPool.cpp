#include <algorithm>
#include <cstddef>
#include <mutex>
#include <numeric>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/ThreadPool.h"

using namespace thread_pool;

class TestThreadPool
{
public:
    /*
     * Thread pool test fixture.
     * Each task has one result, it is zero at the start.
     */
    TestThreadPool()
        : results(TestThreadPool::TaskCount)
    {}

    // delete copy and move operators
    TestThreadPool(const TestThreadPool &) = delete;
    TestThreadPool &operator=(const TestThreadPool &) = delete;
    TestThreadPool(TestThreadPool &&) = delete;
    TestThreadPool &operator=(TestThreadPool &&) = delete;

protected:
    static constexpr std::size_t TaskCount = 1000; // many more tasks than workers
    static constexpr std::size_t WorkerCount = 4;  // workers that share the tasks
    static constexpr int SumSize = 10000;          // ones that each task adds up

protected:
    /*
     * Give the pool tasks that add up a list of ones.
     * A result is right only when its task has run once and to the end.
     */
    void addSummingTasks(ThreadPool::ThreadPool &pool)
    {
        // each task writes only its own element, so they need no lock
        for (std::size_t index = 0; index < TestThreadPool::TaskCount; ++index) {
            const auto task = [this, index]() {
                // real work, so some tasks still run when the queue gets empty
                const std::vector<int> ones(TestThreadPool::SumSize, 1);
                this->results.at(index) += std::accumulate(ones.cbegin(), ones.cend(), 0);
            };
            pool.addTask(task);
        }
    }

    /*
     * Get the number of tasks with a given result.
     */
    [[nodiscard]] std::size_t getTaskCount(const int result) const
    {
        return static_cast<std::size_t>(
            std::count(this->results.cbegin(), this->results.cend(), result));
    }

protected:
    std::vector<int> results; // one result for each task
};

TEST_CASE_METHOD(TestThreadPool, "A wait without tasks ends", "[ThreadPool][testNoTask]")
{
    // a wrong wait would never return, and the test would not end
    ThreadPool::ThreadPool pool(WorkerCount);
    pool.waitForTasks();
    REQUIRE(getTaskCount(0) == TaskCount);
}

TEST_CASE_METHOD(TestThreadPool, "Each of many tasks runs once", "[ThreadPool][testMany]")
{
    // give the workers many tasks and wait until all of them are done
    ThreadPool::ThreadPool pool(WorkerCount);
    addSummingTasks(pool);
    pool.waitForTasks();

    // the order of the tasks is free, so only the results are compared
    REQUIRE(getTaskCount(SumSize) == TaskCount);
}

TEST_CASE_METHOD(TestThreadPool, "An ending pool runs all tasks", "[ThreadPool][testEnd]")
{
    // the pool lives only inside this block
    std::mutex gate;
    {
        // the only worker waits at the locked gate, so the other tasks stay queued
        std::unique_lock<std::mutex> lock(gate);
        ThreadPool::ThreadPool pool(1);
        pool.addTask([&gate]() { const std::lock_guard<std::mutex> guard(gate); });
        addSummingTasks(pool);

        // open the gate, then the end of this block ends the pool
        lock.unlock();
    }

    // the destructor has let the worker finish every task
    REQUIRE(getTaskCount(SumSize) == TaskCount);
}
