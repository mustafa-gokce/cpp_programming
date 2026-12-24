#include <cstdint>
#include <optional>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/Invoice.h"

// three invoices, two of them for Anna
class TestInvoice
{
public:
    std::vector<invoices::Invoice::Invoice> openInvoices{
        invoices::Invoice::Invoice{"Anna", 12000},
        invoices::Invoice::Invoice{"Ben", 4550},
        invoices::Invoice::Invoice{"Anna", 3000},
    };
};

TEST_CASE_METHOD(TestInvoice, "The first invoice of a customer is found", "[Invoice][testFind]")
{
    const std::optional<invoices::Invoice::Invoice> first
        = invoices::Invoice::getFirstInvoiceOf(openInvoices, "Anna");

    REQUIRE(first.has_value());
    REQUIRE(first.value().getCents() == 12000);
}

TEST_CASE_METHOD(TestInvoice, "An unknown customer gives no invoice", "[Invoice][testFind]")
{
    const std::optional<invoices::Invoice::Invoice> first
        = invoices::Invoice::getFirstInvoiceOf(openInvoices, "Carl");

    REQUIRE_FALSE(first.has_value());
}

TEST_CASE_METHOD(TestInvoice, "Above means more than the amount", "[Invoice][testAbove]")
{
    REQUIRE(invoices::Invoice::hasInvoiceAbove(openInvoices, 11999));
    REQUIRE_FALSE(invoices::Invoice::hasInvoiceAbove(openInvoices, 12000));
}

TEST_CASE_METHOD(TestInvoice, "The total is the sum of all amounts", "[Invoice][testTotal]")
{
    REQUIRE(invoices::Invoice::getTotalCents(openInvoices) == 19550);
}

TEST_CASE_METHOD(TestInvoice, "A total too large for int stays right", "[Invoice][testTotal]")
{
    const std::vector<invoices::Invoice::Invoice> largeInvoices{
        invoices::Invoice::Invoice{"Maria", 2000000000},
        invoices::Invoice::Invoice{"Carl", 2000000000},
    };

    REQUIRE(invoices::Invoice::getTotalCents(largeInvoices) == 4000000000);
}
