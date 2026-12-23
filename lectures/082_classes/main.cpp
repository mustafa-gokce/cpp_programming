#include <iostream>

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

/*
 * Get the capacity, or zero when it is below zero.
 */
[[nodiscard]] int getValidCapacity(int capacity);

/*
 * Put water into a tank and tell the user when the tank refuses it.
 */
void fillTank(Tank &tank, int litres);

/*
 * Take water out of a tank and tell the user when the tank refuses it.
 */
void useTank(Tank &tank, int litres);

/*
 * Print the litres in a tank and the litres that fit.
 */
void printTank(const Tank &tank);

int main()
{
    // nothing stops a wrong value
    OpenTank openTank{50};
    openTank.amount -= 80;
    std::cout << "struct: " << openTank.amount << "\n";

    // only fill and use change a Tank, with 50 of 100 litres in it they refuse 80 and 70
    Tank tank(100);
    fillTank(tank, 50);
    useTank(tank, 80);
    fillTank(tank, 70);
    useTank(tank, 20);
    printTank(tank);

    // a wrong capacity becomes zero
    Tank broken(-5);
    fillTank(broken, 10);
}

Tank::Tank(const int capacity)
    : capacity(getValidCapacity(capacity))
    , amount(0)
{}

bool Tank::fill(const int added)
{
    // amount must not be negative
    if (added < 0) {
        return false;
    }

    // water must fit into the tank
    if (added > this->capacity - this->amount) {
        return false;
    }

    // keep the new water
    this->amount += added;

    // water is in the tank
    return true;
}

bool Tank::use(const int used)
{
    // amount must not be negative
    if (used < 0) {
        return false;
    }

    // water must be in the tank
    if (used > this->amount) {
        return false;
    }

    // keep the rest of the water
    this->amount -= used;

    // water is out of the tank
    return true;
}

int Tank::getAmount() const
{
    // expose the amount
    return this->amount;
}

int Tank::getCapacity() const
{
    // expose the capacity
    return this->capacity;
}

int getValidCapacity(const int capacity)
{
    // capacity must not be negative, a tank cannot hold less than zero
    if (capacity < 0) {
        return 0;
    }

    // every other number is a capacity
    return capacity;
}

void fillTank(Tank &tank, const int litres)
{
    // notify the user when the tank refuses the amount
    if (!tank.fill(litres)) {
        std::cerr << "cannot fill " << litres << "\n";
    }
}

void useTank(Tank &tank, const int litres)
{
    // notify the user when the tank refuses the amount
    if (!tank.use(litres)) {
        std::cerr << "cannot use " << litres << "\n";
    }
}

void printTank(const Tank &tank)
{
    // a const reference: only read, no copy
    std::cout << "class: " << tank.getAmount();
    std::cout << " of " << tank.getCapacity() << "\n";
}
