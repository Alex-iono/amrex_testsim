#include <iostream>

#include "AMReX.H"
//#include "interface.hpp"
#include "poisson.hpp"

int main (int argc, char* argv[])
{
    std::cout << "\n" <<
    "##############################\n" <<
    "###    TEST SIMULATION     ###\n" <<
    "##############################" << std::endl;

    // Loading toml settings
    //const IOInterface interface = IOInterface(argc, argv);

    // Create domain and solve with amrex
    amrex::Initialize(argc, argv);
    {
        AmrexPoisson poisson = AmrexPoisson();

        poisson.generate();
        poisson.solve();
        poisson.postprocess();
    }
    amrex::Finalize();

    return 0;
}