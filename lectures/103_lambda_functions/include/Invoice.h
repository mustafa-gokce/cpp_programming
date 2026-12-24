#ifndef INVOICES_INVOICE_H
#define INVOICES_INVOICE_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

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

/*
 * Get the first invoice of a customer.
 * An unknown customer gives an empty optional.
 */
[[nodiscard]] std::optional<Invoice> getFirstInvoiceWithCustomer(
    const std::vector<Invoice> &invoices, const std::string &customer);

/*
 * Get whether any invoice is above an amount in whole cents.
 */
[[nodiscard]] bool isAnyInvoiceAbove(const std::vector<Invoice> &invoices, int64_t cents);

/*
 * Get the sum of all amounts in whole cents.
 */
[[nodiscard]] int64_t getTotalCents(const std::vector<Invoice> &invoices);

/*
 * Get the invoices sorted by amount, the smallest first.
 * Equal amounts are sorted by the name of the customer.
 */
[[nodiscard]] std::vector<Invoice> getSortedInvoices(const std::vector<Invoice> &invoices);

} // namespace invoices::Invoice

#endif // INVOICES_INVOICE_H
