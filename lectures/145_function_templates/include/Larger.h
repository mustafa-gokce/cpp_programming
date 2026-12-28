#ifndef LARGER_LARGER_H
#define LARGER_LARGER_H

namespace larger::Larger {

/*
 * Get a copy of the larger of two values.
 * The compiler creates one function for each type that the calls use.
 * The type needs the operator < and also has to be copyable.
 */
template<typename Type>
[[nodiscard]] Type getLarger(const Type &first, const Type &second)
{
    // the operator < alone decides which value is larger
    if (first < second) {
        return second;
    }

    // the first value is the result when both are equal
    return first;
}

} // namespace larger::Larger

#endif // LARGER_LARGER_H
