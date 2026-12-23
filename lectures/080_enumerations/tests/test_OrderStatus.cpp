#include <catch2/catch_all.hpp>

#include "../include/OrderStatus.h"

TEST_CASE("After PLACED comes PAID")
{
    const order_status::OrderStatus::StatusType next = order_status::OrderStatus::getNext(
        order_status::OrderStatus::StatusType::PLACED);
    REQUIRE(next == order_status::OrderStatus::StatusType::PAID);
}

TEST_CASE("After PAID comes SENT")
{
    const order_status::OrderStatus::StatusType next = order_status::OrderStatus::getNext(
        order_status::OrderStatus::StatusType::PAID);
    REQUIRE(next == order_status::OrderStatus::StatusType::SENT);
}

TEST_CASE("SENT stays SENT")
{
    const order_status::OrderStatus::StatusType next = order_status::OrderStatus::getNext(
        order_status::OrderStatus::StatusType::SENT);
    REQUIRE(next == order_status::OrderStatus::StatusType::SENT);
}

TEST_CASE("UNKNOWN stays UNKNOWN")
{
    const order_status::OrderStatus::StatusType next = order_status::OrderStatus::getNext(
        order_status::OrderStatus::StatusType::UNKNOWN);
    REQUIRE(next == order_status::OrderStatus::StatusType::UNKNOWN);
}

TEST_CASE("Each status has its word")
{
    REQUIRE(order_status::OrderStatus::getText(order_status::OrderStatus::StatusType::UNKNOWN)
            == "unknown");
    REQUIRE(order_status::OrderStatus::getText(order_status::OrderStatus::StatusType::PLACED)
            == "placed");
    REQUIRE(order_status::OrderStatus::getText(order_status::OrderStatus::StatusType::PAID)
            == "paid");
    REQUIRE(order_status::OrderStatus::getText(order_status::OrderStatus::StatusType::SENT)
            == "sent");
}
