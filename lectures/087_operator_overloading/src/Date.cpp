#include "../include/Date.h"

#include <iomanip>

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

std::ostream &operator<<(std::ostream &output, const Date &date)
{
    // remember the fill character of the caller
    const char oldFill = output.fill();

    // month and day always get two digits, 5 becomes 05
    output << date.year << '-' << std::setfill('0');
    output << std::setw(2) << date.month << '-';
    output << std::setw(2) << date.day;

    // leave the stream as it was
    output.fill(oldFill);

    // expose the stream, so another << can follow
    return output;
}

} // namespace date::Date
