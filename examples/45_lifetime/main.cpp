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

    std::cout << "after the block\n";

    // the object ends with its owner
    {
        std::unique_ptr<lifetime::Trace::Trace> first_owner
            = std::make_unique<lifetime::Trace::Trace>("owned");
        std::cout << "the owner lives\n";

        // the vector takes over as owner
        std::vector<std::unique_ptr<lifetime::Trace::Trace>> traces;
        traces.push_back(std::move(first_owner));

        if (first_owner == nullptr) {
            std::cout << "the old owner is empty\n";
        }

        // a new object needs no std::move
        traces.push_back(std::make_unique<lifetime::Trace::Trace>("second"));
    }

    std::cout << "the owner is gone\n";

    // two owners share one object
    {
        const std::shared_ptr<lifetime::Trace::Trace> first_owner
            = std::make_shared<lifetime::Trace::Trace>("shared");

        // a copy is one more owner
        {
            const std::shared_ptr<lifetime::Trace::Trace> second_owner = first_owner;
            std::cout << "owners: " << first_owner.use_count() << '\n';
        }

        std::cout << "owners: " << first_owner.use_count() << '\n';
    }
}
