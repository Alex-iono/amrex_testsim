#include <iostream>
#include "interface.hpp"

int main (int argc, char* argv[])
{
    std::cout << "\n" <<
    "##############################\n" <<
    "###  MANOMETER SIMULATION  ###\n" <<
    "##############################\n" << std::endl;

    // Loading toml settings
    auto interface = Interface(argv[1]);

    // interface tes

    return 0;
}