#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

#include "include/Invoice.h"

int main()
{
    // the amounts are in cents
    const std::vector<invoices::Invoice::Invoice> openInvoices{
        invoices::Invoice::Invoice("Anna", 12000),
        invoices::Invoice::Invoice("Ben", 4550),
        invoices::Invoice::Invoice("Carl", 10000),
        invoices::Invoice::Invoice("Maria", 25000),
    };

    // a lambda: a function without its own name
    const auto isLarge = [](const invoices::Invoice::Invoice &invoice) {
        // 10000 cents are 100.00
        static constexpr int64_t limit = 10000;
        return invoice.getCents() > limit;
    };

    // call it like a function
    if (isLarge(openInvoices.at(0))) {
        std::cout << openInvoices.at(0).getCustomer() << ": large invoice\n";
    }

    // count_if calls the lambda for each invoice
    const int64_t largeCount = std::count_if(openInvoices.cbegin(), openInvoices.cend(), isLarge);
    std::cout << "Invoices above 100.00: " << largeCount << '\n';
}
