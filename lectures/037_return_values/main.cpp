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
    static constexpr int boilingPoint = 100;
    static constexpr int step = 20;

    // one row for each step of the table
    for (int celsius = 0; celsius <= boilingPoint; celsius += step) {
        printRow(celsius);
    }

    // the comparison of body and room has its own function
    printDifference();
}

double getFahrenheit(const double celsius)
{
    // a step of 1 C is a step of 1.8 F, and water freezes at 32 F
    static constexpr double factor = 1.8;
    static constexpr double freezingPoint = 32;

    // expose the temperature in Fahrenheit
    return celsius * factor + freezingPoint;
}

void printRow(const int celsius)
{
    std::cout << celsius << " C = " << getFahrenheit(celsius) << " F\n";
}

void printDifference()
{
    // returned values can go into a calculation: body against room temperature
    static constexpr int room = 20;
    static constexpr int body = 37;
    const double difference = getFahrenheit(body) - getFahrenheit(room);
    std::cout << "Body and room differ by " << difference << " F\n";
}
