#include <iostream>

int main()
{
    // the day is a number: 1 is Monday and 7 is Sunday
    int day = 0;
    int hour = 0;

    // refuse what is no number, or below 1, or above 7: || means or
    std::cout << "Type the day, 1 (Monday) to 7 (Sunday): ";
    if (!(std::cin >> day) || day < 1 || day > 7) {
        std::cerr << "I need a day from 1 to 7\n";
        return 1;
    }

    // the hour is checked in the same way, from 0 to 23
    std::cout << "Type the hour, 0 to 23: ";
    if (!(std::cin >> hour) || hour < 0 || hour > 23) {
        std::cerr << "I need an hour from 0 to 23\n";
        return 1;
    }

    // open from 9 to 18, but not on Sunday: && means and, ! means not
    const bool sunday = day == 7;
    const bool openingHour = hour >= 9 && hour < 18;
    if (!sunday && openingHour) {
        std::cout << "The shop is open\n";
    } else {
        std::cout << "The shop is closed\n";
    }
}
