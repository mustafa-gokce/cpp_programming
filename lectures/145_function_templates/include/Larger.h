#ifndef LARGER_LARGER_H
#define LARGER_LARGER_H

namespace larger::Larger {

/*
 * Get the larger of two values.
 * The compiler creates one function for each type that the calls use.
 */
template<typename Type>
[[nodiscard]] Type getLarger(const Type &first, const Type &second)
{
    // works for every type that has the operator <
    if (first < second) {
        return second;
    }
    return first;
}

} // namespace larger::Larger

#endif // LARGER_LARGER_H
