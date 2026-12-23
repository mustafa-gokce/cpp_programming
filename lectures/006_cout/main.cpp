#include <iostream>

int main()
{
    // a title in a frame of stars, the fifth line stays empty
    std::cout << "**************************\n";
    std::cout << "*    Happy birthday,     *\n";
    std::cout << "*          Sam!          *\n";
    std::cout << "**************************\n";
    std::cout << "\n";

    // the invitation, one line can come from several pieces
    std::cout << "Party on " << "Saturday " << "at 3.\n";
    std::cout << "There is cake ";
    std::cout << "and music.\n";
    std::cout << "Bring a friend!\nSee you there!\n";
}
