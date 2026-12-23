#ifndef DATE_DATE_H
#define DATE_DATE_H

namespace date::Date {

// a day in the calendar
struct Date
{
    int year;  // for example 2027
    int month; // 1 to 12
    int day;   // 1 to 31
};

/*
 * Compare two dates.
 * They are equal when year, month and day are equal.
 */
[[nodiscard]] bool operator==(const Date &first, const Date &second);

} // namespace date::Date

#endif // DATE_DATE_H
