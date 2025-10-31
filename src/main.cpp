#include <iostream>

#include "interface.hpp"
#include "mesh.hpp"

int main (int argc, char* argv[])
{
    std::cout << "\n" <<
    "##############################\n" <<
    "###  MANOMETER SIMULATION  ###\n" <<
    "##############################" << std::endl;

    // Loading toml settings
    const IOInterface interface = IOInterface(argc, argv);

    const IOInterface& test_ptr = interface;
    // Create domain
    Mesh mesh = Mesh(interface);
    mesh.generate();

    return 0;
}