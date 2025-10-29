#include <iostream>

#include <AMReX.H>
#include <AMReX_EB2.H>
#include <AMReX_EB2_IF.H>
#include <AMReX_PlotFileUtil.H>

#include "interface.hpp"

int main (int argc, char* argv[])
{
    std::cout << "\n" <<
    "##############################\n" <<
    "###  MANOMETER SIMULATION  ###\n" <<
    "##############################" << std::endl;

    // Loading toml settings
    auto interface = IOInterface(argc, argv);


    int n_cell = 128; 
    int max_grid_size = 32;
    // AMREX
    amrex::Initialize(argc, argv);
    {
        amrex::Geometry geom;
        {
            // Domain
            amrex::RealBox rb({-1.3,-1.3,-0.475}, {1.3,1.3,0.5}); // physical domain
            amrex::Array<int,AMREX_SPACEDIM> is_periodic{false, false, false};
            amrex::Geometry::Setup(&rb, 0, is_periodic.data());
            amrex::Box domain(amrex::IntVect(0), amrex::IntVect(n_cell-1));
            geom.define(domain);
        }

        // volumes
        amrex::EB2::SphereIF sphere(0.5, {0.0,0.0,0.0}, false);
        amrex::EB2::BoxIF cube({-0.4,-0.4,-0.4}, {0.4,0.4,0.4}, false);
        auto cubesphere = amrex::EB2::makeIntersection(sphere, cube);

        amrex::EB2::CylinderIF cylinder_x(0.25, 0, {0.0,0.0,0.0}, false);
        amrex::EB2::CylinderIF cylinder_y(0.25, 1, {0.0,0.0,0.0}, false);
        amrex::EB2::CylinderIF cylinder_z(0.25, 2, {0.0,0.0,0.0}, false);
        auto three_cylinders = amrex::EB2::makeUnion(cylinder_x, cylinder_y, cylinder_z);

        auto csg = amrex::EB2::makeDifference(cubesphere, three_cylinders);

        auto gshop = amrex::EB2::makeShop(csg);
        amrex::EB2::Build(gshop, geom, 0, 0);

        // MultiFab
        amrex::MultiFab mf;
        {
            amrex::BoxArray ba(geom.Domain());
            ba.maxSize(max_grid_size);
            amrex::DistributionMapping dm{ba};

            std::unique_ptr<amrex::EBFArrayBoxFactory> factory = amrex::makeEBFabFactory(geom, ba, dm, {2,2,2}, amrex::EBSupport::full);

            mf.define(ba, dm, 1, 0, amrex::MFInfo(), *factory);
            mf.setVal(1.0);
        }

        // write to plt
        amrex::EB_WriteSingleLevelPlotfile("plt", mf, {"rho"}, geom, 0.0, 0);

    }
    amrex::Finalize();

    return 0;
}