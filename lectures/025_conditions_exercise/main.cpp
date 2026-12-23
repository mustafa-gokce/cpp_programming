#include <iostream>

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

    // day must be a number, 1 is Monday and 7 is Sunday
    std::cout << "Type the day, 1 (Monday) to 7 (Sunday): ";
    if (!(std::cin >> day) || day < 1 || day > 7) {
        std::cerr << "I need a day from 1 to 7\n";
        return 1;
    }

    // under 6 is free, from 6 to 17 costs 5 euros, from 18 costs 10
    int price = 0;
    if (age >= 18) {
        price = 10;
    } else if (age >= 6) {
        price = 5;
    }

    // at the weekend a ticket costs 2 euros more, a free one stays free
    const bool weekend = day >= 6;
    if (weekend && price > 0) {
        price += 2;
    }

    // the result
    std::cout << "Your ticket costs " << price << " euros\n";
}
