#ifndef SHARED_COUNTER_COUNTER_H
#define SHARED_COUNTER_COUNTER_H

#include <mutex>

namespace shared_counter::Counter {

class Counter final
{
public:
    /*
     * Counter that starts at zero.
     */
    Counter();
    ~Counter();

    // delete copy constructor and copy assignment operator
    Counter(const Counter &) = delete;
    Counter &operator=(const Counter &) = delete;

    // delete move constructor and move assignment operator
    Counter(Counter &&) = delete;
    Counter &operator=(Counter &&) = delete;

public:
    /*
     * Add one, several threads may do this at the same time.
     */
    void add();

    /*
     * Get the sum of all steps.
     */
    [[nodiscard]] int getValue() const;

private:
    mutable std::mutex mutex; // protects value
    int value;                // sum of all steps
};

} // namespace shared_counter::Counter

#endif // SHARED_COUNTER_COUNTER_H
