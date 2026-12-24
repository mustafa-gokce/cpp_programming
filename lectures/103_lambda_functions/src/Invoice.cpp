#include "../include/Invoice.h"

#include <algorithm>
#include <numeric>

namespace invoices::Invoice {

Invoice::Invoice(const std::string &customer, const int64_t cents)
    : customer(customer)
    , cents(cents)
{}

std::string Invoice::getCustomer() const
{
    // expose the customer
    return this->customer;
}

int64_t Invoice::getCents() const
{
    // expose the amount
    return this->cents;
}

std::optional<Invoice> getFirstInvoiceWithCustomer(const std::vector<Invoice> &invoices,
                                                   const std::string &customer)
{
    // the wanted invoice is from this customer
    const auto isFromCustomer = [&customer](const Invoice &invoice) {
        return invoice.getCustomer() == customer;
    };

    // invoice must be found, find_if stops at the first match
    const std::vector<Invoice>::const_iterator iterator = std::find_if(invoices.cbegin(),
                                                                       invoices.cend(),
                                                                       isFromCustomer);
    if (iterator == invoices.cend()) {
        return std::nullopt;
    }

    // expose a copy of the invoice
    return *iterator;
}

bool isAnyInvoiceAbove(const std::vector<Invoice> &invoices, const int64_t cents)
{
    // is there one: the answer is true or false
    const auto isAbove = [cents](const Invoice &invoice) { return invoice.getCents() > cents; };
    return std::any_of(invoices.cbegin(), invoices.cend(), isAbove);
}

int64_t getTotalCents(const std::vector<Invoice> &invoices)
{
    // how much together: the lambda adds one amount to the sum so far
    const auto addCents = [](const int64_t sum, const Invoice &invoice) {
        return sum + invoice.getCents();
    };

    // the type of the start value is the type of the sum
    static constexpr int64_t start = 0;

    // expose the sum of all amounts
    return std::accumulate(invoices.cbegin(), invoices.cend(), start, addCents);
}

std::vector<Invoice> getSortedInvoices(const std::vector<Invoice> &invoices)
{
    // sort a copy, the given vector stays as it is
    std::vector<Invoice> sortedInvoices = invoices;

    // true means that first comes before second
    const auto isBefore = [](const Invoice &first, const Invoice &second) {
        if (first.getCents() == second.getCents()) {
            return first.getCustomer() < second.getCustomer();
        }
        return first.getCents() < second.getCents();
    };

    // std::sort asks isBefore which of two comes first
    std::sort(sortedInvoices.begin(), sortedInvoices.end(), isBefore);

    // expose the sorted copy
    return sortedInvoices;
}

} // namespace invoices::Invoice
