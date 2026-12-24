#ifndef INVOICES_INVOICE_H
#define INVOICES_INVOICE_H

#include <cstdint>
#include <string>

namespace invoices::Invoice {

// one invoice to a customer
class Invoice
{
public:
    /*
     * Create an invoice with an amount in whole cents.
     */
    explicit Invoice(const std::string &customer, const int64_t cents);

public:
    /*
     * Get the name of the customer.
     */
    [[nodiscard]] std::string getCustomer() const;

    /*
     * Get the amount in whole cents.
     */
    [[nodiscard]] int64_t getCents() const;

private:
    std::string customer; // name
    int64_t cents;        // amount
};

} // namespace invoices::Invoice

#endif // INVOICES_INVOICE_H
