#ifndef LEAP_YEAR_LEAP_YEAR_H
#define LEAP_YEAR_LEAP_YEAR_H

namespace leap_year {

/*
 * Test whether a year has a 29th of February.
 * The year must be 1583 or later, because the rule belongs to the calendar that began in 1582.
 */
[[nodiscard]] bool isLeapYear(int year);

} // namespace leap_year

#endif // LEAP_YEAR_LEAP_YEAR_H
