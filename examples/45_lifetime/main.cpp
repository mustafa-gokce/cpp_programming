#include <iostream>
#include <memory>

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

    std::cout << "after the block\n";

    // the object ends with its owner
    {
        const std::unique_ptr<lifetime::Trace::Trace> owner
            = std::make_unique<lifetime::Trace::Trace>("owned");
        std::cout << "the owner lives\n";
    }

    std::cout << "the owner is gone\n";
}
