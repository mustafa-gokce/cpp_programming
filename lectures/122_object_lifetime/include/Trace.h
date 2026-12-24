#ifndef LIFETIME_TRACE_H
#define LIFETIME_TRACE_H

#include <string>

namespace lifetime::Trace {

class Trace
{
public:
    /*
     * Object that prints when it starts and when it ends.
     */
    explicit Trace(const std::string &name);

    /*
     * Print that the object ends.
     * This is the destructor, it runs by itself.
     */
    ~Trace();

private:
    const std::string name; // name of the object, printed in both lines
};

} // namespace lifetime::Trace

#endif // LIFETIME_TRACE_H
