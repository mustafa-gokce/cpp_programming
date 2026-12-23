#ifndef TICKET_TICKET_PRICE_H
#define TICKET_TICKET_PRICE_H

namespace ticket {

/*
 * Get the price of a ticket in euros.
 * The age must be from 0 to 120 and the day from 1 (Monday) to 7 (Sunday).
 */
[[nodiscard]] int getPrice(int age, int day);

} // namespace ticket

#endif // TICKET_TICKET_PRICE_H
