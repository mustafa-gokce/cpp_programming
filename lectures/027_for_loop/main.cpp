#include <iostream>

int main()
{
    // from 1 to 5: with <= the loop runs for 5 too, so five times
    for (int number = 1; number <= 5; ++number) {
        // squared means: the number times itself
        std::cout << number << " squared is " << number * number << "\n";
    }
}
