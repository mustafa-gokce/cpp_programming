#include "../include/Percent.h"

#include <stdexcept>

namespace percent::Percent {

Percent::Percent(const int value)
    : value(value)
{
    // value must be from 0 to 100, else no object is created
    static constexpr int maximum = 100;
    if (value < 0 || value > maximum) {
        throw std::invalid_argument("the percentage must be from 0 to 100");
    }
}

int Percent::getValue() const
{
    // expose the value
    return this->value;
}

} // namespace percent::Percent
