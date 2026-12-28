#include <iostream>
#include <thread>

int main()
{
    // one variable that both threads change
    int counter = 0;

    // the work of one thread is to add one, a million times
    const auto countUp = [&counter]() {
        static constexpr int stepCount = 1000000;
        for (int step = 0; step < stepCount; ++step) {
            // wrong on purpose: nothing stops the other thread between read and write
            ++counter;
        }
    };

    // two threads do this work at the same time
    std::thread first(countUp);
    std::thread second(countUp);
    first.join();
    second.join();

    // steps of one thread can overwrite steps of the other, so the sum is not reliable
    std::cout << "counter: " << counter << '\n';
}
