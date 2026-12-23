#include "../include/Date.h"

namespace date::Date {

bool operator==(const Date &first, const Date &second)
{
    // compare one part after the other
    const bool sameYear = first.year == second.year;
    const bool sameMonth = first.month == second.month;
    const bool sameDay = first.day == second.day;

    // all three have to be the same
    return sameYear && sameMonth && sameDay;
}

} // namespace date::Date
