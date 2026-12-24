#include "../include/EventLog.h"

namespace event_log::EventLog {

void write(std::ostream &output, const std::vector<std::string> &events)
{
    // the caller chooses where the text goes
    for (const std::string &event : events) {
        output << event << '\n';
    }
}

std::vector<std::string> read(std::istream &input)
{
    // one event for each line, until no line is left
    std::vector<std::string> events;
    std::string line;
    while (std::getline(input, line)) {
        events.push_back(line);
    }

    return events;
}

} // namespace event_log::EventLog
