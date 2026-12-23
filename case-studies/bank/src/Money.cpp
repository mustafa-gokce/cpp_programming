#include "../include/Money.h"

namespace bank::Money {

std::string getMoneyText(const int64_t cents)
{
    // whole units and the cents left
    constexpr int CENTS_PER_UNIT = 100;
    int64_t units = cents / CENTS_PER_UNIT;
    int64_t rest = cents % CENTS_PER_UNIT;

    // the sign is written once, in front
    std::string sign;
    if (cents < 0) {
        sign = "-";
        units = -units;
        rest = -rest;
    }

    // below 10 the cents need a zero
    constexpr int TWO_DIGITS = 10;
    std::string separator = ".";
    if (rest < TWO_DIGITS) {
        separator = ".0";
    }

    return sign + std::to_string(units) + separator + std::to_string(rest);
}

} // namespace bank::Money
