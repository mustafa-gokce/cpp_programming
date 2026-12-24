#ifndef BANK_SETTINGS_H
#define BANK_SETTINGS_H

#include <cstdint>

namespace bank::Settings {

/*
 * Limits of one command.
 */
constexpr int64_t MAXIMUM_CENTS = 100000000; // largest amount in cents

} // namespace bank::Settings

#endif // BANK_SETTINGS_H
