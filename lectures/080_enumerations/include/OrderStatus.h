#ifndef ORDER_STATUS_ORDER_STATUS_H
#define ORDER_STATUS_ORDER_STATUS_H

#include <cstdint>
#include <string>

namespace order_status::OrderStatus {

/*
 * The status of an order: one of these values.
 */
enum class StatusType : uint8_t {
    UNKNOWN = 0, // not set
    PLACED = 1,  // ordered, not paid
    PAID = 2,    // paid, not sent
    SENT = 3,    // on the way
};

/*
 * Get the status that comes after this one.
 * A sent or unknown order keeps its status.
 */
[[nodiscard]] StatusType getNext(StatusType status);

/*
 * Get the word for a status, to show it to a person.
 */
[[nodiscard]] std::string getText(StatusType statusType);

} // namespace order_status::OrderStatus

#endif // ORDER_STATUS_ORDER_STATUS_H
