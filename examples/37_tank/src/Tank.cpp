#include "../include/Tank.h"

#include <iostream>

namespace tank::Tank {

Tank::Tank(const int capacity)
    : capacity(capacity)
    , amount(0)
{
    // a tank cannot hold less than zero
    if (capacity < 0) {
        std::cerr << "wrong capacity " << capacity << "\n";
        this->capacity = 0;
    }
}

void Tank::fill(const int added)
{
    // never above the capacity
    if (added < 0 || added > this->capacity - this->amount) {
        std::cerr << "cannot fill " << added << "\n";
        return;
    }
    this->amount += added;
}

void Tank::use(const int used)
{
    // never below zero
    if (used < 0 || used > this->amount) {
        std::cerr << "cannot use " << used << "\n";
        return;
    }
    this->amount -= used;
}

int Tank::getAmount() const
{
    return this->amount;
}

int Tank::getCapacity() const
{
    return this->capacity;
}

} // namespace tank::Tank
