#include "LeapYear.h"

namespace leap_year {

bool isLeapYear(const int year)
{
    // the three numbers of the rule
    constexpr int LEAP_STEP = 4;
    constexpr int CENTURY = 100;
    constexpr int FOUR_CENTURIES = 400;

    // the exception to the exception comes first: 2000 is a leap year
    if (year % FOUR_CENTURIES == 0) {
        return true;
    }

    // the other full centuries are not: 1900
    if (year % CENTURY == 0) {
        return false;
    }

    return year % LEAP_STEP == 0;
}

} // namespace leap_year
