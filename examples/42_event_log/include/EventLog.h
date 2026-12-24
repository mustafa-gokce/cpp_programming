#ifndef EVENT_LOG_EVENT_LOG_H
#define EVENT_LOG_EVENT_LOG_H

#include <istream>
#include <ostream>
#include <string>
#include <vector>

namespace event_log::EventLog {

/*
 * Write each event on its own line.
 * The output can be the screen, a file or a text in memory.
 */
void write(std::ostream &output, const std::vector<std::string> &events);

/*
 * Get the events of an input, one event for each line.
 */
[[nodiscard]] std::vector<std::string> read(std::istream &input);

} // namespace event_log::EventLog

#endif // EVENT_LOG_EVENT_LOG_H
