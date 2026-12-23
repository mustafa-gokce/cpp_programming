#include "LeapYear.h"

namespace leap_year {

bool isLeapYear(const int year)
{
    // the three numbers of the rule
    static constexpr int leapStep = 4;
    static constexpr int century = 100;
    static constexpr int fourCenturies = 400;

    // the exception to the exception comes first: 2000 is a leap year
    if (year % fourCenturies == 0) {
        return true;
    }

    // the other full centuries are not: 1900
    if (year % century == 0) {
        return false;
    }

    // of the other years every fourth is a leap year
    return year % leapStep == 0;
}

} // namespace leap_year
