#include <iostream>

// a struct: all members are open
struct OpenTank
{
    int amount; // litres of water
};

// a class: the members are private
class Tank
{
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
    [[nodiscard]] int getAmount();

private:
    int capacity = 100; // litres that fit
    int amount = 0;     // litres inside
};

int main()
{
    // nothing stops a wrong value
    OpenTank openTank{50};
    openTank.amount -= 80;
    std::cout << "struct: " << openTank.amount << "\n";

    // only fill and use change a Tank
    Tank tank;
    tank.fill(50);
    tank.use(80);
    tank.fill(70);
    tank.use(20);
    std::cout << "class: " << tank.getAmount() << "\n";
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

int Tank::getAmount()
{
    return this->amount;
}
