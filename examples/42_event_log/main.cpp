#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "include/EventLog.h"

int main()
{
    // ifstream reads from a file
    const std::string fileName = "events.txt";
    std::ifstream file(fileName);

    // stop if the file is not open
    if (!file) {
        std::cerr << "Cannot open " << fileName << '\n';
        return 1;
    }

    // read all events of the file
    const std::vector<std::string> events = event_log::EventLog::read(file);

    // the file is there, but it has no line
    if (events.empty()) {
        std::cout << fileName << " is empty\n";
    }

    // write the events to the screen
    event_log::EventLog::write(std::cout, events);

    // ofstream writes to a file
    const std::string copyName = "events_copy.txt";
    std::ofstream copy(copyName);
    if (!copy) {
        std::cerr << "Cannot open " << copyName << '\n';
        return 1;
    }

    // the same function writes to the file
    event_log::EventLog::write(copy, events);
}
