#include "../include/Invoice.h"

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

} // namespace invoices::Invoice
