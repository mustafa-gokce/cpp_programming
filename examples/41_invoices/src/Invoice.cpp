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
    return this->customer;
}

int64_t Invoice::getCents() const
{
    return this->cents;
}

std::optional<Invoice> getFirstInvoiceOf(const std::vector<Invoice> &invoices,
                                         const std::string &customer)
{
    // where is it: find_if stops at the first match
    const auto isFromCustomer = [&customer](const Invoice &invoice) {
        return invoice.getCustomer() == customer;
    };
    const std::vector<Invoice>::const_iterator found = std::find_if(invoices.begin(),
                                                                    invoices.end(),
                                                                    isFromCustomer);

    // end() means that no invoice matches
    if (found == invoices.end()) {
        return std::nullopt;
    }
    return *found;
}

bool hasInvoiceAbove(const std::vector<Invoice> &invoices, const int64_t cents)
{
    // is there one: the answer is true or false
    const auto isAbove = [cents](const Invoice &invoice) { return invoice.getCents() > cents; };
    return std::any_of(invoices.begin(), invoices.end(), isAbove);
}

int64_t getTotalCents(const std::vector<Invoice> &invoices)
{
    // how much together: the lambda adds one amount to the sum so far
    const auto addCents = [](const int64_t sum, const Invoice &invoice) {
        return sum + invoice.getCents();
    };

    // the type of the start value is the type of the sum
    const int64_t start = 0;
    return std::accumulate(invoices.begin(), invoices.end(), start, addCents);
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

    std::sort(sortedInvoices.begin(), sortedInvoices.end(), isBefore);
    return sortedInvoices;
}

} // namespace invoices::Invoice
