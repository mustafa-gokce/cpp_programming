#include <catch2/catch_all.hpp>

#include "../include/OrderStatus.h"

TEST_CASE("After PLACED comes PAID")
{
    const order::StatusType next = order::getNext(order::StatusType::PLACED);

    REQUIRE(next == order::StatusType::PAID);
}

TEST_CASE("After PAID comes SENT")
{
    const order::StatusType next = order::getNext(order::StatusType::PAID);

    REQUIRE(next == order::StatusType::SENT);
}

TEST_CASE("SENT stays SENT")
{
    const order::StatusType next = order::getNext(order::StatusType::SENT);

    REQUIRE(next == order::StatusType::SENT);
}
