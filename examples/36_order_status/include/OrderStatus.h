#ifndef ORDER_STATUS_ORDER_STATUS_H
#define ORDER_STATUS_ORDER_STATUS_H

#include <cstdint>
#include <string>

namespace order {

/*
 * The status of an order: one of these values.
 */
enum class StatusType : uint8_t {
    UNKNOWN = 0, // not set
    PLACED,      // ordered, not paid
    PAID,        // paid, not sent
    SENT         // on the way
};

/*
 * Get the status that comes after this one.
 * A sent or unknown order keeps its status.
 */
[[nodiscard]] StatusType getNext(StatusType status);

/*
 * Get the word for a status, to show it to a person.
 */
[[nodiscard]] std::string getText(StatusType status);

} // namespace order

#endif // ORDER_STATUS_ORDER_STATUS_H
