#include <filesystem>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include <catch2/catch_all.hpp>

#include "../include/TemporaryFile.h"

/*
 * Report with a title and a file.
 * It writes none of the five functions.
 */
struct Report
{
    // not const, a move takes the content of both members
    std::string title;                                // name of the report
    copy_and_move::TemporaryFile::TemporaryFile file; // text of the report
};

// the compiler checks it when it builds the test: a move of a report does not throw
static_assert(std::is_nothrow_move_constructible_v<Report>, "moving a report can throw");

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
    copy_and_move::TemporaryFile::TemporaryFile file; // file with the text draft, may be moved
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

TEST_CASE_METHOD(TestTemporaryFile, "A move takes the file", "[TemporaryFile][testMove]")
{
    const std::string path = file.getPath();
    const copy_and_move::TemporaryFile::TemporaryFile archive = std::move(file);
    REQUIRE(archive.getPath() == path);
    REQUIRE(archive.getText() == "draft");
    REQUIRE(file.getPath().empty());
}

TEST_CASE_METHOD(TestTemporaryFile, "A move removes the old file", "[TemporaryFile][testMove]")
{
    copy_and_move::TemporaryFile::TemporaryFile other("other");
    const std::string oldPath = other.getPath();
    other = std::move(file);
    REQUIRE(other.getText() == "draft");
    REQUIRE_FALSE(std::filesystem::exists(oldPath));
}

TEST_CASE_METHOD(TestTemporaryFile, "A moved object can be used again", "[TemporaryFile][testMove]")
{
    const copy_and_move::TemporaryFile::TemporaryFile archive = std::move(file);
    file.setText("new draft");
    REQUIRE(file.getText() == "new draft");
    REQUIRE_FALSE(file.getPath() == archive.getPath());
}

TEST_CASE_METHOD(TestTemporaryFile, "The members copy a report", "[TemporaryFile][testReport]")
{
    const Report report{"January", file};
    const Report copy = report;
    REQUIRE(copy.title == "January");
    REQUIRE(copy.file.getText() == "draft");
    REQUIRE_FALSE(copy.file.getPath() == report.file.getPath());
}

TEST_CASE_METHOD(TestTemporaryFile, "A vector grows without a copy", "[TemporaryFile][testVector]")
{
    // three new files, and not one more while the vector grows
    const int before = copy_and_move::TemporaryFile::TemporaryFile::getCreatedCount();
    std::vector<copy_and_move::TemporaryFile::TemporaryFile> files;
    files.push_back(copy_and_move::TemporaryFile::TemporaryFile("one"));
    files.push_back(copy_and_move::TemporaryFile::TemporaryFile("two"));
    files.push_back(copy_and_move::TemporaryFile::TemporaryFile("three"));

    // the three files of the vector are the only new ones
    REQUIRE(copy_and_move::TemporaryFile::TemporaryFile::getCreatedCount() == before + 3);
    REQUIRE(files.front().getText() == "one");
}
