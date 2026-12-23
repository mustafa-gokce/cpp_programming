#include "../include/Money.h"

namespace bank::Money {

std::string getMoneyText(const int64_t cents)
{
    // whole units and the cents left
    static constexpr int centsPerUnit = 100;
    int64_t units = cents / centsPerUnit;
    int64_t rest = cents % centsPerUnit;

    // the sign is written once, in front
    std::string sign;
    if (cents < 0) {
        sign = "-";
        units = -units;
        rest = -rest;
    }

    // below 10 the cents need a zero
    static constexpr int twoDigits = 10;
    std::string separator = ".";
    if (rest < twoDigits) {
        separator = ".0";
    }

    // expose the amount, for example -3.05
    return sign + std::to_string(units) + separator + std::to_string(rest);
}

} // namespace bank::Money
