#include <set>
#include <string>

#include <catch2/catch_all.hpp>

#include "../include/Guard.h"
#include "../include/Merchant.h"

// what every test of a character needs
class TestCharacter
{
public:
    /*
     * Create a guard and a merchant.
     */
    TestCharacter()
        : guard("lamp")
        , merchant()
    {}

public:
    text_game::Guard::Guard guard;          // looks for a lamp
    text_game::Merchant::Merchant merchant; // not visited yet
};

TEST_CASE_METHOD(TestCharacter, "A guard asks for a missing item", "[Character][testGuard]")
{
    text_game::Character::Character &character = guard;

    REQUIRE(character.talk({"key"}) == "Guard: I am looking for the lamp.");
}

TEST_CASE_METHOD(TestCharacter, "A guard sees the item of the player", "[Character][testGuard]")
{
    text_game::Character::Character &character = guard;

    REQUIRE(character.talk({"key", "lamp"}) == "Guard: Good, you have the lamp.");
}

TEST_CASE_METHOD(TestCharacter, "A merchant knows a second visit", "[Character][testMerchant]")
{
    text_game::Character::Character &character = merchant;
    const std::set<std::string> items;

    REQUIRE(character.talk(items) == "Merchant: Welcome, stranger.");
    REQUIRE(character.talk(items) == "Merchant: Welcome back.");
    REQUIRE(character.talk(items) == "Merchant: Welcome back.");
}
