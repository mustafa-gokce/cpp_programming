#include "../include/Tank.h"

namespace tank::Tank {

/*
 * Get the capacity, or zero when it is below zero.
 */
static int getValidCapacity(const int capacity)
{
    // capacity must not be negative, a tank cannot hold less than zero
    if (capacity < 0) {
        return 0;
    }

    // every other number is a capacity
    return capacity;
}

Tank::Tank(const int capacity)
    : capacity(getValidCapacity(capacity))
    , amount(0)
{}

bool Tank::fill(const int added)
{
    // amount must not be negative
    if (added < 0) {
        return false;
    }

    // water must fit into the tank
    if (added > this->capacity - this->amount) {
        return false;
    }

    // keep the new water
    this->amount += added;

    // water is in the tank
    return true;
}

bool Tank::use(const int used)
{
    // amount must not be negative
    if (used < 0) {
        return false;
    }

    // water must be in the tank
    if (used > this->amount) {
        return false;
    }

    // keep the rest of the water
    this->amount -= used;

    // water is out of the tank
    return true;
}

int Tank::getAmount() const
{
    // expose the amount
    return this->amount;
}

int Tank::getCapacity() const
{
    // expose the capacity
    return this->capacity;
}

} // namespace tank::Tank
