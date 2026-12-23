#include "../include/OrderStatus.h"

namespace order_status::OrderStatus {

StatusType getNext(const StatusType status)
{
    // a placed order gets paid
    if (status == StatusType::PLACED) {
        return StatusType::PAID;
    }

    // a paid order gets sent
    if (status == StatusType::PAID) {
        return StatusType::SENT;
    }

    // sent and unknown stay
    return status;
}

} // namespace order_status::OrderStatus
