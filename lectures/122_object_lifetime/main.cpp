#include <iostream>
#include <memory>
#include <utility>
#include <vector>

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

    // the object ends with its owner
    {
        std::unique_ptr<lifetime::Trace::Trace> firstOwner
            = std::make_unique<lifetime::Trace::Trace>("owned");
        std::cout << "the owner lives\n";

        // the vector takes over as owner
        std::vector<std::unique_ptr<lifetime::Trace::Trace>> traces;
        traces.push_back(std::move(firstOwner));

        // std::move has left nullptr in the old owner
        if (firstOwner == nullptr) {
            std::cout << "the old owner is empty\n";
        }

        // a new object needs no std::move
        traces.push_back(std::make_unique<lifetime::Trace::Trace>("second"));
    }

    // the block has ended, and all that it owned with it
    std::cout << "the owner is gone\n";
}
