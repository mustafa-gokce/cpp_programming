#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/Invoice.h"

class TestInvoice
{
public:
    /*
     * Invoice test fixture.
     * It has two invoices of Anna and one of Ben.
     */
    TestInvoice()
        : openInvoices{invoices::Invoice::Invoice("Anna", 12000),
                       invoices::Invoice::Invoice("Ben", 4550),
                       invoices::Invoice::Invoice("Anna", 3000)}
    {}

public:
    const std::vector<invoices::Invoice::Invoice> openInvoices; // three invoices, two of Anna
};

TEST_CASE_METHOD(TestInvoice, "The first invoice of a customer is found", "[Invoice][testFind]")
{
    const std::optional<invoices::Invoice::Invoice> first
        = invoices::Invoice::getFirstInvoiceWithCustomer(openInvoices, "Anna");
    REQUIRE(first.has_value());
    REQUIRE(first.value().getCents() == 12000);
}

TEST_CASE_METHOD(TestInvoice, "An unknown customer gives no invoice", "[Invoice][testFind]")
{
    const std::optional<invoices::Invoice::Invoice> first
        = invoices::Invoice::getFirstInvoiceWithCustomer(openInvoices, "Carl");
    REQUIRE_FALSE(first.has_value());
}

TEST_CASE_METHOD(TestInvoice, "Above means more than the amount", "[Invoice][testAbove]")
{
    REQUIRE(invoices::Invoice::isAnyInvoiceAbove(openInvoices, 11999));
    REQUIRE_FALSE(invoices::Invoice::isAnyInvoiceAbove(openInvoices, 12000));
}

TEST_CASE_METHOD(TestInvoice, "The total is the sum of all amounts", "[Invoice][testTotal]")
{
    REQUIRE(invoices::Invoice::getTotalCents(openInvoices) == 19550);
}

TEST_CASE_METHOD(TestInvoice, "A total too large for int stays right", "[Invoice][testTotal]")
{
    const std::vector<invoices::Invoice::Invoice> largeInvoices{
        invoices::Invoice::Invoice("Maria", 2000000000),
        invoices::Invoice::Invoice("Carl", 2000000000),
    };
    REQUIRE(invoices::Invoice::getTotalCents(largeInvoices) == 4000000000);
}

TEST_CASE_METHOD(TestInvoice, "Numbers and texts are sorted with std::sort", "[Invoice][testSort]")
{
    std::vector<int64_t> amounts{12000, 4550, 3000};
    std::vector<std::string> names{"Maria", "Ben", "Anna"};
    std::sort(amounts.begin(), amounts.end());
    std::sort(names.begin(), names.end());
    REQUIRE(amounts == std::vector<int64_t>{3000, 4550, 12000});
    REQUIRE(names == std::vector<std::string>{"Anna", "Ben", "Maria"});
}

TEST_CASE_METHOD(TestInvoice, "The smallest amount comes first", "[Invoice][testSort]")
{
    // sort the three invoices
    const std::vector<invoices::Invoice::Invoice> sorted = invoices::Invoice::getSortedInvoices(
        openInvoices);

    // the smallest amount comes first
    REQUIRE(sorted.at(0).getCents() == 3000);
    REQUIRE(sorted.at(1).getCents() == 4550);
    REQUIRE(sorted.at(2).getCents() == 12000);
}

TEST_CASE_METHOD(TestInvoice, "For equal amounts the name decides", "[Invoice][testSort]")
{
    // both amounts are the same
    const std::vector<invoices::Invoice::Invoice> equalInvoices{
        invoices::Invoice::Invoice("Maria", 5000),
        invoices::Invoice::Invoice("Ben", 5000),
    };

    // sort the two invoices
    const std::vector<invoices::Invoice::Invoice> sorted = invoices::Invoice::getSortedInvoices(
        equalInvoices);

    // the name decides, so Ben is the first
    REQUIRE(sorted.at(0).getCustomer() == "Ben");
    REQUIRE(sorted.at(1).getCustomer() == "Maria");
}
