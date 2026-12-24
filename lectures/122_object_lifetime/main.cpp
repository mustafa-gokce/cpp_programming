#include <iostream>

#include "include/Trace.h"

int main()
{
    // lives until the end of main
    const lifetime::Trace::Trace outer("outer");

    // inner ends with its block
    {
        const lifetime::Trace::Trace inner("inner");
        std::cout << "inside the block\n";
    }

    // inner is gone, outer still lives
    std::cout << "after the block\n";
}
