#include <iostream>

#include "include/Tank.h"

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

    // only fill and use change a Tank
    tank::Tank::Tank tank{100};
    tank.fill(50);
    tank.use(80);
    tank.fill(70);
    tank.use(20);
    printTank(tank);

    // a wrong capacity becomes zero
    tank::Tank::Tank broken{-5};
    broken.fill(10);
}

void printTank(const tank::Tank::Tank &tank)
{
    // a const reference: only read, no copy
    std::cout << "class: " << tank.getAmount();
    std::cout << " of " << tank.getCapacity() << "\n";
}
