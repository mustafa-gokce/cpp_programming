#include <iostream>

int main()
{
    // the size of the cinema: rows, and seats in each row
    static constexpr int rowCount = 3;
    static constexpr int seatCount = 5;

    // the outer loop goes through the rows
    int printedCount = 0;
    for (int row = 1; row <= rowCount; ++row) {
        // the inner loop prints all seats of this row, from 1 again
        for (int seat = 1; seat <= seatCount; ++seat) {
            std::cout << "[" << row << "-" << seat << "]";
            ++printedCount;
        }

        // the row is complete, so the line ends here
        std::cout << "\n";
    }

    // the inner loop has counted each seat that it printed
    std::cout << "Seats: " << printedCount << "\n";
}
