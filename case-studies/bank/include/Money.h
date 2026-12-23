#ifndef BANK_MONEY_H
#define BANK_MONEY_H

#include <cstdint>
#include <string>

namespace bank::Money {

/*
 * Get an amount of money as a text, such as 12.50.
 * The amount is given in whole cents and may be negative.
 */
[[nodiscard]] std::string getMoneyText(int64_t cents);

} // namespace bank::Money

#endif // BANK_MONEY_H
