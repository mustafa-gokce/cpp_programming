#include <cstddef>
#include <filesystem>
#include <fstream>
#include <optional>
#include <set>
#include <string>

#include <catch2/catch_all.hpp>

#include "../include/FileFinder.h"

using namespace thread_pool;

class TestFileFinder
{
public:
    /*
     * File finder test fixture.
     * Its folder is empty at the start of each test.
     */
    TestFileFinder()
        : folder("test_files")
    {
        // create the folder again, without the files of an earlier test
        std::filesystem::remove_all(this->folder);
        std::filesystem::create_directory(this->folder);
    }

    // delete copy and move operators
    TestFileFinder(const TestFileFinder &) = delete;
    TestFileFinder &operator=(const TestFileFinder &) = delete;
    TestFileFinder(TestFileFinder &&) = delete;
    TestFileFinder &operator=(TestFileFinder &&) = delete;

protected:
    /*
     * Write a text into a new file of the folder.
     */
    void writeFile(const std::string &name, const std::string &text) const
    {
        std::ofstream(this->folder / name) << text;
    }

protected:
    const std::filesystem::path folder; // folder with the files of the test
};

TEST_CASE_METHOD(TestFileFinder, "Equal files share a group", "[FileFinder][testEqual]")
{
    // write the same text into two files
    writeFile("first.txt", "milk and bread");
    writeFile("second.txt", "milk and bread");

    // one group with both names
    const std::optional<FileFinder::HashGroups> groups = FileFinder::getHashGroups(folder);
    REQUIRE(groups.has_value());
    REQUIRE(groups->size() == static_cast<std::size_t>(1));
    REQUIRE(groups->cbegin()->second == std::set<std::string>{"first.txt", "second.txt"});
}

TEST_CASE_METHOD(TestFileFinder, "Other content splits groups", "[FileFinder][testOther]")
{
    // write two files that differ in one word
    writeFile("first.txt", "milk and bread");
    writeFile("second.txt", "milk and butter");

    // one group for each text
    const std::optional<FileFinder::HashGroups> groups = FileFinder::getHashGroups(folder);
    REQUIRE(groups.has_value());
    REQUIRE(groups->size() == static_cast<std::size_t>(2));
}

TEST_CASE_METHOD(TestFileFinder, "A folder inside is left out", "[FileFinder][testFolder]")
{
    // write one file, and create a folder beside it
    writeFile("first.txt", "milk and bread");
    std::filesystem::create_directory(folder / "inside");

    // only the file has a group
    const std::optional<FileFinder::HashGroups> groups = FileFinder::getHashGroups(folder);
    REQUIRE(groups.has_value());
    REQUIRE(groups->size() == static_cast<std::size_t>(1));
}

TEST_CASE_METHOD(TestFileFinder, "A missing folder fails", "[FileFinder][testMissing]")
{
    REQUIRE_FALSE(FileFinder::getHashGroups(folder / "nothing").has_value());
}
