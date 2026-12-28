#include <cstddef>
#include <iostream>

#include "include/ThreadPool.h"

int main()
{
    // the pool lives only inside this block
    {
        static constexpr std::size_t workerCount = 4;
        const thread_pool::ThreadPool::ThreadPool pool(workerCount);
    }

    // the destructor has joined the workers, so this line comes last
    std::cout << "the pool is gone\n";
}
