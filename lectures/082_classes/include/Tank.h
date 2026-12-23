#ifndef TANK_TANK_H
#define TANK_TANK_H

namespace tank::Tank {

/*
 * A struct: all members are open.
 */
struct OpenTank
{
    int amount = 0; // water in the tank in litres
};

class Tank
{
public:
    /*
     * Water tank with a fixed capacity in litres.
     * A new tank is empty.
     * A negative capacity becomes zero.
     */
    explicit Tank(int capacity);

public:
    /*
     * Put water into the tank and get whether the amount was right.
     * A wrong amount changes nothing.
     */
    [[nodiscard]] bool fill(int added);

    /*
     * Take water out of the tank and get whether the amount was right.
     * A wrong amount changes nothing.
     */
    [[nodiscard]] bool use(int used);

    /*
     * Get the litres in the tank.
     */
    [[nodiscard]] int getAmount() const;

    /*
     * Get the litres that fit into the tank.
     */
    [[nodiscard]] int getCapacity() const;

private:
    const int capacity; // capacity in litres
    int amount;         // water in the tank in litres
};

} // namespace tank::Tank

#endif // TANK_TANK_H
