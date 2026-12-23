#include <iostream>

/*
 * Get the temperature in Fahrenheit for one in Celsius.
 */
[[nodiscard]] double getFahrenheit(double celsius);

/*
 * Print one row of the table.
 */
void printRow(int celsius);

/*
 * Print how far body and room temperature are apart in Fahrenheit.
 */
void printDifference();

int main()
{
    // the table goes from freezing to boiling water
    constexpr int BOILING_POINT = 100;
    constexpr int STEP = 20;

    for (int celsius = 0; celsius <= BOILING_POINT; celsius += STEP) {
        printRow(celsius);
    }

    printDifference();
}

double getFahrenheit(const double celsius)
{
    // a step of 1 C is a step of 1.8 F, and water freezes at 32 F
    constexpr double FACTOR = 1.8;
    constexpr double FREEZING_POINT = 32;

    return celsius * FACTOR + FREEZING_POINT;
}

void printRow(const int celsius)
{
    std::cout << celsius << " C = " << getFahrenheit(celsius) << " F\n";
}

void printDifference()
{
    // returned values can go into a calculation: body against room temperature
    constexpr int ROOM = 20;
    constexpr int BODY = 37;
    const double difference = getFahrenheit(BODY) - getFahrenheit(ROOM);
    std::cout << "Body and room differ by " << difference << " F\n";
}
