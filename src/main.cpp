#include <iostream>

#include "AMReX.H"
#include "interface.hpp"
#include "poisson.hpp"

int main (int argc, char* argv[])
{
    std::cout << "\n" <<
    "##############################\n" <<
    "###  MANOMETER SIMULATION  ###\n" <<
    "##############################" << std::endl;

    // Loading toml settings
    const IOInterface interface = IOInterface(argc, argv);

    // Create domain and solve with amrex
    int amrex_argc = 1;
    amrex::Initialize(amrex_argc, argv);
    {
        AmrexPoisson poisson = AmrexPoisson(interface);

        poisson.generate();
        poisson.solve();
        poisson.postprocess();
    }
    amrex::Finalize();

    return 0;
}