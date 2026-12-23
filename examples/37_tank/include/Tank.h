#ifndef TANK_TANK_H
#define TANK_TANK_H

namespace tank::Tank {

// a struct: all members are open
struct OpenTank
{
    int amount; // litres of water
};

// a class: the values are private
class Tank
{
public:
    /*
     * Create an empty tank that holds this many litres.
     * A negative capacity becomes zero.
     */
    explicit Tank(const int capacity);

public:
    /*
     * Put water into the tank.
     * A wrong amount changes nothing.
     */
    void fill(const int added);

    /*
     * Take water out of the tank.
     * A wrong amount changes nothing.
     */
    void use(const int used);

    /*
     * Get the litres in the tank.
     */
    [[nodiscard]] int getAmount() const;

    /*
     * Get the litres that fit into the tank.
     */
    [[nodiscard]] int getCapacity() const;

private:
    int capacity; // litres that fit
    int amount;   // litres inside
};

} // namespace tank::Tank

#endif // TANK_TANK_H
