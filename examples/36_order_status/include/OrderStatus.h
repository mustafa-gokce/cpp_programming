#ifndef ORDER_STATUS_ORDER_STATUS_H
#define ORDER_STATUS_ORDER_STATUS_H

#include <cstdint>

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

} // namespace order

#endif // ORDER_STATUS_ORDER_STATUS_H
