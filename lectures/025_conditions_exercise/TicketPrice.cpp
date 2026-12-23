#include "TicketPrice.h"

namespace ticket {

int getPrice(const int age, const int day)
{
    // where a new price starts
    static constexpr int childAge = 6;
    static constexpr int adultAge = 18;
    static constexpr int saturday = 6;

    // the prices in euros
    static constexpr int childPrice = 5;
    static constexpr int adultPrice = 10;
    static constexpr int weekendExtra = 2;

    // the youngest are free
    int price = 0;
    if (age >= adultAge) {
        price = adultPrice;
    } else if (age >= childAge) {
        price = childPrice;
    }

    // at the weekend a ticket costs more, a free one stays free
    const bool weekend = day >= saturday;
    if (weekend && price > 0) {
        price += weekendExtra;
    }

    // expose the price of the ticket, 0 when it is free
    return price;
}

} // namespace ticket
