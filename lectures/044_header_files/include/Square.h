#ifndef SQUARE_SQUARE_H
#define SQUARE_SQUARE_H

#include "../include/Limits.h"

namespace square {

/*
 * Get the square of a number: the number times itself.
 * The number must be from -MAXIMUM_NUMBER to MAXIMUM_NUMBER.
 */
[[nodiscard]] int getSquare(int number);

} // namespace square

#endif // SQUARE_SQUARE_H
