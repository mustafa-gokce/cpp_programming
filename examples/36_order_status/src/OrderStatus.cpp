#include "../include/OrderStatus.h"

namespace order {

StatusType getNext(const StatusType status)
{
    // without a next step the status stays
    StatusType next = status;

    // one case for each status
    switch (status) {
    case StatusType::UNKNOWN: {
        break;
    }
    case StatusType::PLACED: {
        next = StatusType::PAID;
        break;
    }
    case StatusType::PAID: {
        next = StatusType::SENT;
        break;
    }
    case StatusType::SENT: {
        break;
    }
    }

    return next;
}

std::string getText(const StatusType status)
{
    // the switch fills in the word
    std::string text;

    // one case for each status
    switch (status) {
    case StatusType::UNKNOWN: {
        text = "unknown";
        break;
    }
    case StatusType::PLACED: {
        text = "placed";
        break;
    }
    case StatusType::PAID: {
        text = "paid";
        break;
    }
    case StatusType::SENT: {
        text = "sent";
        break;
    }
    }

    return text;
}

} // namespace order
