#ifndef INVOICES_INVOICE_H
#define INVOICES_INVOICE_H

#include <cstdint>
#include <string>

namespace invoices::Invoice {

class Invoice
{
public:
    /*
     * One invoice to a customer.
     * The amount is in whole cents.
     */
    explicit Invoice(const std::string &customer, int64_t cents);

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
    std::string customer; // name of the customer
    int64_t cents;        // amount in cents
};

} // namespace invoices::Invoice

#endif // INVOICES_INVOICE_H
