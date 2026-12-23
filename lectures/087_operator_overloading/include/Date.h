#ifndef DATE_DATE_H
#define DATE_DATE_H

#include <ostream>

namespace date::Date {

/*
 * A day in the calendar.
 */
struct Date
{
    const int year = 0;  // year of the date, for example 2027
    const int month = 0; // month of the year, 1 to 12
    const int day = 0;   // day of the month, 1 to 31
};

/*
 * Compare two dates.
 * They are equal when year, month and day are equal.
 */
[[nodiscard]] bool operator==(const Date &first, const Date &second);

/*
 * Write a date to a stream, for example 2027-01-05.
 * The stream is returned, so that the next << can use it.
 */
std::ostream &operator<<(std::ostream &output, const Date &date);

} // namespace date::Date

#endif // DATE_DATE_H
