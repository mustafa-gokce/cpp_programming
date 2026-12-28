#include "../include/Counter.h"

namespace shared_counter::Counter {

Counter::Counter()
    : value(0)
{}

Counter::~Counter() = default;

void Counter::add()
{
    // the guard locks the mutex, and unlocks it at the end of this block
    const std::lock_guard<std::mutex> guard(this->mutex);
    ++this->value;
}

int Counter::getValue() const
{
    // lock for reading too, another thread may be adding right now
    const std::lock_guard<std::mutex> guard(this->mutex);

    // expose the value
    return this->value;
}

} // namespace shared_counter::Counter
