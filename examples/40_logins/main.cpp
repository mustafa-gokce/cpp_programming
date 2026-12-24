#include <iostream>
#include <set>
#include <string>

int main()
{
    // one insert for each login today
    std::set<std::string> users;
    users.insert("maria");
    users.insert("ben");
    users.insert("maria");
    users.insert("anna");
    users.insert("ben");

    // every name is in the set only once
    std::cout << "Users today: " << users.size() << '\n';
    for (const std::string &user : users) {
        std::cout << user << '\n';
    }

    // for a set, count gives 1 or 0
    std::cout << "ben: " << users.count("ben") << '\n';

    // take one name out of the set
    users.erase("ben");
    std::cout << "ben after erase: " << users.count("ben") << '\n';
}
