#include <iostream>

int main()
{
    // the temperature outside, in whole degrees Celsius
    const int temperature = 0;

    // only the block of the first true condition runs, the others are skipped
    if (temperature <= 0) {
        std::cout << "Frost\n";
    } else if (temperature < 15) {
        std::cout << "Cold\n";
    } else if (temperature < 25) {
        std::cout << "Warm\n";
    } else {
        std::cout << "Hot\n";
    }
}
