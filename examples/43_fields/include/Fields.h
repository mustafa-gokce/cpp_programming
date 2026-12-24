#ifndef FIELDS_FIELDS_H
#define FIELDS_FIELDS_H

#include <string>
#include <vector>

namespace fields::Fields {

/*
 * Get the parts of a line that stand between the separators.
 * A missing part is an empty text, and an empty line has no parts.
 */
[[nodiscard]] std::vector<std::string> getFields(const std::string &line, char separator);

} // namespace fields::Fields

#endif // FIELDS_FIELDS_H
