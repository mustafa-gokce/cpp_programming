#include <iostream>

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
     */
    explicit Tank(const int capacity);

public:
    /*
     * Put water into the tank.
     */
    void fill(const int added);

    /*
     * Take water out of the tank.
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

    // only fill and use change a Tank
    Tank tank{100};
    tank.fill(50);
    tank.use(80);
    tank.fill(70);
    tank.use(20);
    printTank(tank);

    // a wrong capacity becomes zero
    Tank broken{-5};
    broken.fill(10);
}

void printTank(const Tank &tank)
{
    // a const reference: only read, no copy
    std::cout << "class: " << tank.getAmount();
    std::cout << " of " << tank.getCapacity() << "\n";
}

Tank::Tank(const int capacity)
    : capacity(capacity)
    , amount(0)
{
    // a tank cannot hold less than zero
    if (capacity < 0) {
        std::cerr << "wrong capacity " << capacity << "\n";
        this->capacity = 0;
    }
}

void Tank::fill(const int added)
{
    // never above the capacity
    if (added < 0 || added > this->capacity - this->amount) {
        std::cerr << "cannot fill " << added << "\n";
        return;
    }
    this->amount += added;
}

void Tank::use(const int used)
{
    // never below zero
    if (used < 0 || used > this->amount) {
        std::cerr << "cannot use " << used << "\n";
        return;
    }
    this->amount -= used;
}

int Tank::getAmount() const
{
    return this->amount;
}

int Tank::getCapacity() const
{
    return this->capacity;
}
