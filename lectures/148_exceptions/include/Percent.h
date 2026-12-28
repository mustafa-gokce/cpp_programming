#ifndef PERCENT_PERCENT_H
#define PERCENT_PERCENT_H

namespace percent::Percent {

class Percent final
{
public:
    /*
     * Percentage from 0 to 100.
     * A value outside 0 to 100 throws std::invalid_argument.
     */
    explicit Percent(int value);

public:
    /*
     * Get the value.
     */
    [[nodiscard]] int getValue() const;

private:
    const int value; // percentage from 0 to 100
};

} // namespace percent::Percent

#endif // PERCENT_PERCENT_H
