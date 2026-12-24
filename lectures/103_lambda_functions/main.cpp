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

    // limit must be 0 or more, 10000 cents are 100.00
    int64_t limit = 0;
    std::cout << "Limit in cents: ";
    if (!(std::cin >> limit) || limit < 0) {
        std::cerr << "Please type a whole number, 0 or more\n";
        return 1;
    }

    // limit is captured as a copy, callCount as a reference
    int64_t callCount = 0;
    const auto isLarge = [limit, &callCount](const invoices::Invoice::Invoice &invoice) {
        ++callCount;
        return invoice.getCents() > limit;
    };

    // call it like a function
    if (isLarge(openInvoices.at(0))) {
        std::cout << openInvoices.at(0).getCustomer() << ": large invoice\n";
    }

    // count_if calls the lambda for each invoice
    const int64_t largeCount = std::count_if(openInvoices.cbegin(), openInvoices.cend(), isLarge);
    std::cout << "Invoices above " << limit << " cents: " << largeCount << '\n';

    // the lambda has changed the variable of main
    std::cout << "Calls of the lambda: " << callCount << '\n';
}
