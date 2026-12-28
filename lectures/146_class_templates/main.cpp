#include <iostream>
#include <string>

#include "include/History.h"

int main()
{
    // the type between the angle brackets is the type of the value
    history::History::History<std::string> title("Draft");
    history::History::History<int> quantity(1);

    // each change keeps the value before it
    title.setValue("Report");
    quantity.setValue(2);
    quantity.setValue(5);
    std::cout << title.getValue() << ": " << quantity.getValue() << '\n';

    // go back one step at a time, as long as there is an old value
    while (quantity.undo()) {
        std::cout << "quantity " << quantity.getValue() << '\n';
    }
    while (title.undo()) {
        std::cout << "title " << title.getValue() << '\n';
    }
}
