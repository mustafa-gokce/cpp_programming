#include <catch2/catch_all.hpp>

int main(int argc, char *argv[])
{
    // show passed tests too, in the order in which they are declared
    Catch::Session session;
    session.configData().showSuccessfulTests = true;
    session.configData().runOrder = Catch::TestRunOrder::Declared;

    // the arguments must be known
    const int result = session.applyCommandLine(argc, argv);
    if (result != 0) {
        return result;
    }

    // run the tests
    return session.run();
}
