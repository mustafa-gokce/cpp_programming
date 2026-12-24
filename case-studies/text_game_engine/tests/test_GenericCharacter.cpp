#include <set>
#include <string>

#include <catch2/catch_all.hpp>

#include "../include/Guard.h"
#include "../include/Merchant.h"

using namespace text_game;

class TestGenericCharacter
{
public:
    /*
     * Generic character test fixture.
     * It has a guard and a merchant.
     */
    TestGenericCharacter()
        : guard("lamp")
        , merchant()
    {}

    // delete copy and move operators
    TestGenericCharacter(const TestGenericCharacter &) = delete;
    TestGenericCharacter &operator=(const TestGenericCharacter &) = delete;
    TestGenericCharacter(TestGenericCharacter &&) = delete;
    TestGenericCharacter &operator=(TestGenericCharacter &&) = delete;

protected:
    Guard::Guard guard;          // guard that looks for a lamp
    Merchant::Merchant merchant; // merchant without a visit
};

TEST_CASE_METHOD(TestGenericCharacter,
                 "A guard asks for a missing item",
                 "[GenericCharacter][testGuard]")
{
    GenericCharacter::GenericCharacter &character = guard;
    REQUIRE(character.talk({"key"}) == "Guard: I am looking for the lamp.");
}

TEST_CASE_METHOD(TestGenericCharacter,
                 "A guard sees the item of the player",
                 "[GenericCharacter][testGuard]")
{
    GenericCharacter::GenericCharacter &character = guard;
    REQUIRE(character.talk({"key", "lamp"}) == "Guard: Good, you have the lamp.");
}

TEST_CASE_METHOD(TestGenericCharacter,
                 "A merchant knows a second visit",
                 "[GenericCharacter][testMerchant]")
{
    GenericCharacter::GenericCharacter &character = merchant;
    const std::set<std::string> items;
    REQUIRE(character.talk(items) == "Merchant: Welcome, stranger.");
    REQUIRE(character.talk(items) == "Merchant: Welcome back.");
    REQUIRE(character.talk(items) == "Merchant: Welcome back.");
}
