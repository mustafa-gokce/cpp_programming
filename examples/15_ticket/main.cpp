#include <iostream>

#include "TicketPrice.h"

int main()
{
    // start values, the person types the real ones
    int age = 0;
    int day = 0;

    // the age first: it must be a number that can be an age
    std::cout << "Type your age: ";
    if (!(std::cin >> age) || age < 0 || age > 120) {
        std::cerr << "I need an age from 0 to 120\n";
        return 1;
    }

    // the day is a number: 1 is Monday and 7 is Sunday
    std::cout << "Type the day, 1 (Monday) to 7 (Sunday): ";
    if (!(std::cin >> day) || day < 1 || day > 7) {
        std::cerr << "I need a day from 1 to 7\n";
        return 1;
    }

    // the rule has its own file, here we only ask and print
    const int price = ticket::getPrice(age, day);

    // the result
    std::cout << "Your ticket costs " << price << " euros\n";
}
