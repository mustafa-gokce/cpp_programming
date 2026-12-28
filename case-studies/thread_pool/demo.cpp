#include <chrono>
#include <cstddef>
#include <iostream>
#include <thread>

#include "include/ThreadPool.h"

int main()
{
    // the pool lives only inside this block
    {
        static constexpr std::size_t workerCount = 4;
        const thread_pool::ThreadPool::ThreadPool pool(workerCount);

        // there is no work, so the workers fall asleep during this pause
        static constexpr std::chrono::seconds pauseTime = std::chrono::seconds(1);
        std::this_thread::sleep_for(pauseTime);
        std::cout << "the pool ends now\n";
    }

    // the destructor has joined the workers, so this line comes last
    std::cout << "the pool is gone\n";
}
