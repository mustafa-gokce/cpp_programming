#include "../include/Invoice.h"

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

} // namespace invoices::Invoice
