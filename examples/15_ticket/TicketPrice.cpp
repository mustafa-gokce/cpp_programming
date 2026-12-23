#include "TicketPrice.h"

namespace ticket {

int getPrice(const int age, const int day)
{
    // where a new price starts
    constexpr int CHILD_AGE = 6;
    constexpr int ADULT_AGE = 18;
    constexpr int SATURDAY = 6;

    // the prices in euros
    constexpr int CHILD_PRICE = 5;
    constexpr int ADULT_PRICE = 10;
    constexpr int WEEKEND_EXTRA = 2;

    // the youngest are free
    int price = 0;
    if (age >= ADULT_AGE) {
        price = ADULT_PRICE;
    } else if (age >= CHILD_AGE) {
        price = CHILD_PRICE;
    }

    // at the weekend a ticket costs more, a free one stays free
    const bool weekend = day >= SATURDAY;
    if (weekend && price > 0) {
        price += WEEKEND_EXTRA;
    }

    return price;
}

} // namespace ticket
