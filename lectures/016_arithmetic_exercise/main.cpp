#include <iostream>

int main()
{
    // what we know: kilometres, litres for 100 kilometres, cents for one litre, people
    const double distance = 300;
    const double fuelUse = 6;
    const int fuelPrice = 150;
    const int personCount = 4;

    // what we calculate, one small step after the other
    const double fuel = distance / 100 * fuelUse;
    const double tripCost = fuel * fuelPrice;
    const double costForEach = tripCost / personCount;

    // what we want to see
    std::cout << "Fuel: " << fuel << " litres\n";
    std::cout << "Trip: " << tripCost << " cents\n";
    std::cout << "Each person: " << costForEach << " cents\n";
}
