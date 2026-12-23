#include <iostream>

#include "TicketPrice.h"

int main()
{
    // the largest age and the last day that the machine takes
    static constexpr int maximumAge = 120;
    static constexpr int maximumDay = 7;

    // start values, the person types the real ones
    int age = 0;
    int day = 0;

    // the age first: it must be a number that can be an age
    std::cout << "Type your age: ";
    if (!(std::cin >> age) || age < 0 || age > maximumAge) {
        std::cerr << "I need an age from 0 to " << maximumAge << "\n";
        return 1;
    }

    // day must be a number, 1 is Monday and 7 is Sunday
    std::cout << "Type the day, 1 (Monday) to 7 (Sunday): ";
    if (!(std::cin >> day) || day < 1 || day > maximumDay) {
        std::cerr << "I need a day from 1 to " << maximumDay << "\n";
        return 1;
    }

    // the rule has its own file, here we only ask and print
    const int price = ticket::getPrice(age, day);

    // the result
    std::cout << "Your ticket costs " << price << " euros\n";
}
