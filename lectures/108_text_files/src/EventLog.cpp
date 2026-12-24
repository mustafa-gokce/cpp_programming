#include "../include/EventLog.h"

#include <algorithm>

namespace event_log::EventLog {

void write(std::ostream &output, const std::vector<std::string> &events)
{
    // iterate over the events, the caller chooses where the text goes
    std::for_each(events.cbegin(), events.cend(), [&output](const std::string &event) {
        output << event << '\n';
    });
}

std::vector<std::string> read(std::istream &input)
{
    // one event for each line, until no line is left
    std::vector<std::string> events;
    std::string line;
    while (std::getline(input, line)) {
        events.push_back(line);
    }

    // expose the events
    return events;
}

} // namespace event_log::EventLog
