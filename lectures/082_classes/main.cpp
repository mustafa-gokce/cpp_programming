#include <iostream>

#include "include/Tank.h"

/*
 * Put water into a tank and tell the user when the tank refuses it.
 */
void fillTank(tank::Tank::Tank &tank, int litres);

/*
 * Take water out of a tank and tell the user when the tank refuses it.
 */
void useTank(tank::Tank::Tank &tank, int litres);

/*
 * Print the litres in a tank and the litres that fit.
 */
void printTank(const tank::Tank::Tank &tank);

int main()
{
    // nothing stops a wrong value
    tank::Tank::OpenTank openTank{50};
    openTank.amount -= 80;
    std::cout << "struct: " << openTank.amount << "\n";

    // only fill and use change a Tank, with 50 of 100 litres in it they refuse 80 and 70
    tank::Tank::Tank tank(100);
    fillTank(tank, 50);
    useTank(tank, 80);
    fillTank(tank, 70);
    useTank(tank, 20);
    printTank(tank);

    // a wrong capacity becomes zero
    tank::Tank::Tank broken(-5);
    fillTank(broken, 10);
}

void fillTank(tank::Tank::Tank &tank, const int litres)
{
    // notify the user when the tank refuses the amount
    if (!tank.fill(litres)) {
        std::cerr << "cannot fill " << litres << "\n";
    }
}

void useTank(tank::Tank::Tank &tank, const int litres)
{
    // notify the user when the tank refuses the amount
    if (!tank.use(litres)) {
        std::cerr << "cannot use " << litres << "\n";
    }
}

void printTank(const tank::Tank::Tank &tank)
{
    // a const reference: only read, no copy
    std::cout << "class: " << tank.getAmount();
    std::cout << " of " << tank.getCapacity() << "\n";
}
