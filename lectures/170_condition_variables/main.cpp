#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

int main()
{
    // the mutex protects the value and the flag, the condition variable wakes a sleeper
    std::mutex mutex;
    std::condition_variable condition;
    double temperature = 0.0;
    bool ready = false;

    // the second thread provides the measurement
    std::thread sensor([&mutex, &condition, &temperature, &ready]() {
        // a real program would read a device here
        static constexpr double measured = 21.5;

        // write while the mutex is locked, the end of this block unlocks it
        {
            const std::lock_guard<std::mutex> guard(mutex);
            temperature = measured;
            ready = true;
        }

        // wake the thread that waits
        condition.notify_one();
    });

    // wait must unlock and lock again, a std::lock_guard cannot do that
    std::unique_lock<std::mutex> lock(mutex);

    // sleep until the flag is true, the mutex is free during the sleep
    condition.wait(lock, [&ready]() { return ready; });

    // the mutex is locked again, so the value is safe to read
    std::cout << "temperature: " << temperature << '\n';

    // the second thread must end before its object does
    sensor.join();
}
