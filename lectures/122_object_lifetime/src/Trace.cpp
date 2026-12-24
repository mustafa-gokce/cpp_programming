#include "../include/Trace.h"

#include <iostream>

namespace lifetime::Trace {

Trace::Trace(const std::string &name)
    : name(name)
{
    // runs when the object is made
    std::cout << "start " << this->name << '\n';
}

Trace::~Trace()
{
    // runs when the object ends
    std::cout << "end " << this->name << '\n';
}

} // namespace lifetime::Trace
