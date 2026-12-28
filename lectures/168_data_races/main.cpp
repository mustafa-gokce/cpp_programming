#include <iostream>
#include <thread>

#include "include/Counter.h"

int main()
{
    // one counter that both threads change
    shared_counter::Counter::Counter counter;

    // the work of one thread is to add one, a million times
    const auto countUp = [&counter]() {
        static constexpr int stepCount = 1000000;
        for (int step = 0; step < stepCount; ++step) {
            counter.add();
        }
    };

    // two threads do this work at the same time
    std::thread first(countUp);
    std::thread second(countUp);
    first.join();
    second.join();

    // no step is lost, so every run prints the same sum
    std::cout << "counter: " << counter.getValue() << '\n';
}
