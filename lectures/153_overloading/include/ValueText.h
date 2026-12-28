#ifndef OVERLOADING_VALUE_TEXT_H
#define OVERLOADING_VALUE_TEXT_H

#include <string>

namespace overloading::ValueText {

/*
 * Get a value as a text for a report.
 * A bool becomes yes or no, and a text gets quotation marks.
 * A decimal number is rounded to two digits.
 */
[[nodiscard]] std::string getText(bool value);
[[nodiscard]] std::string getText(int value);
[[nodiscard]] std::string getText(double value);
[[nodiscard]] std::string getText(const std::string &value);

} // namespace overloading::ValueText

#endif // OVERLOADING_VALUE_TEXT_H
