#ifndef LIFETIME_TRACE_H
#define LIFETIME_TRACE_H

#include <string>

namespace lifetime::Trace {

// an object that says when it starts and ends
class Trace
{
public:
    /*
     * Create the object and print that it starts.
     */
    explicit Trace(const std::string &name);

    /*
     * Print that the object ends.
     * This is the destructor, it runs by itself.
     */
    ~Trace();

private:
    std::string name; // printed in both lines
};

} // namespace lifetime::Trace

#endif // LIFETIME_TRACE_H
