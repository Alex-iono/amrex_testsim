#include <iostream>
#include "interface.hpp"


int main (int argc, char* argv[])
{
    std::cout << "\n" <<
    "##############################\n" <<
    "###  MANOMETER SIMULATION  ###\n" <<
    "##############################" << std::endl;

    auto interface = IOInterface(argc, argv);
    // Loading toml settings

    return 0;
}