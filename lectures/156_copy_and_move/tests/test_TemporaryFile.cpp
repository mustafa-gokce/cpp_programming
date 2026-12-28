#include <filesystem>
#include <string>

#include <catch2/catch_all.hpp>

#include "../include/TemporaryFile.h"

class TestTemporaryFile
{
public:
    /*
     * Temporary file test fixture.
     * It has one file with a short text.
     */
    TestTemporaryFile()
        : file("draft")
    {}

    // delete copy and move operators
    TestTemporaryFile(const TestTemporaryFile &) = delete;
    TestTemporaryFile &operator=(const TestTemporaryFile &) = delete;
    TestTemporaryFile(TestTemporaryFile &&) = delete;
    TestTemporaryFile &operator=(TestTemporaryFile &&) = delete;

protected:
    const copy_and_move::TemporaryFile::TemporaryFile file; // file with the text draft
};

TEST_CASE_METHOD(TestTemporaryFile, "A file ends with its object", "[TemporaryFile][testEnd]")
{
    // remember the path, the inner object is gone after the block
    std::string path;
    {
        const copy_and_move::TemporaryFile::TemporaryFile inner("short life");
        path = inner.getPath();
        REQUIRE(std::filesystem::exists(path));
    }

    // the inner file is gone, the file of the fixture is still there
    REQUIRE_FALSE(std::filesystem::exists(path));
    REQUIRE(std::filesystem::exists(file.getPath()));
}

TEST_CASE_METHOD(TestTemporaryFile, "All objects share one count", "[TemporaryFile][testStatic]")
{
    // other tests have created files too, so only the difference counts
    const int before = copy_and_move::TemporaryFile::TemporaryFile::getCreatedCount();
    const copy_and_move::TemporaryFile::TemporaryFile second("second");
    const copy_and_move::TemporaryFile::TemporaryFile third("third");

    // both files count, and each has its own path
    REQUIRE(copy_and_move::TemporaryFile::TemporaryFile::getCreatedCount() == before + 2);
    REQUIRE_FALSE(second.getPath() == third.getPath());
}

TEST_CASE_METHOD(TestTemporaryFile, "A copy gets its own file", "[TemporaryFile][testCopy]")
{
    // a change of the copy must not reach the original
    {
        copy_and_move::TemporaryFile::TemporaryFile copy = file;
        REQUIRE(copy.getText() == "draft");
        copy.setText("changed");
        REQUIRE(file.getText() == "draft");
    }

    // the copy is gone, the file of the original is still there
    REQUIRE(file.getText() == "draft");
}

TEST_CASE_METHOD(TestTemporaryFile, "An assignment keeps the file", "[TemporaryFile][testCopy]")
{
    copy_and_move::TemporaryFile::TemporaryFile other("other");
    const std::string path = other.getPath();
    other = file;
    REQUIRE(other.getText() == "draft");
    REQUIRE(other.getPath() == path);
}
