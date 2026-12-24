#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "include/EventLog.h"

int main()
{
    // file must be open, ifstream reads from it
    const std::string fileName = "events.txt";
    std::ifstream file(fileName);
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

    // copy must be open, ofstream writes to it
    const std::string copyName = "events_copy.txt";
    std::ofstream copy(copyName);
    if (!copy) {
        std::cerr << "Cannot open " << copyName << '\n';
        return 1;
    }

    // every event must be in the copy, close writes the rest
    event_log::EventLog::write(copy, events);
    copy.close();
    if (!copy) {
        std::cerr << "Cannot write " << copyName << '\n';
        return 1;
    }
}
