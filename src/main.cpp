#include <AMReX_EB2.H>
#include <AMReX_EB2_IF.H>
#include <AMReX_PlotFileUtil.H>
#include <AMReX.H>
#include "AMReX_BoxArray.H"
#include "AMReX_DistributionMapping.H"

#include <cstdint>
#include <iostream>
#include <string>

#include "interface.hpp"

int main (int argc, char* argv[])
{
    std::cout << "\n" <<
    "##############################\n" <<
    "###  MANOMETER SIMULATION  ###\n" <<
    "##############################" << std::endl;

    // Loading toml settings
    auto interface = IOInterface(argc, argv);
    int n_cell = static_cast<int>(interface.safe_get<int64_t>("mesh.n_cells"));
    int max_grid_size = static_cast<int>(interface.safe_get<int64_t>("mesh.max_grid_size"));

    // AMREX
    int amrex_argc = 1; // to prevent amrex from trying to parse the input file
    amrex::Initialize(amrex_argc, argv);
    {

        double domain_x = interface.safe_get<double>("geometry.domain.x_dim");
        double domain_y = interface.safe_get<double>("geometry.domain.y_dim");
        double domain_z = interface.safe_get<double>("geometry.domain.z_dim");

        amrex::Geometry geom;
        amrex::BoxArray grids;
        amrex::DistributionMapping dmap;
        {
            // Physical domain - rectangular box
            amrex::RealBox rb({0.,0.,0.}, {domain_x,domain_y,domain_z});
            amrex::Array<int,AMREX_SPACEDIM> is_periodic{false, false, false};
            amrex::Geometry::Setup(&rb, 0, is_periodic.data());
            amrex::Box domain(amrex::IntVect{0,0,0},
                       amrex::IntVect{n_cell-1,n_cell-1,n_cell-1});
            geom.define(domain);
            // meshing (?)
            grids.define(domain); // define the BoxArray to be a single grid
            grids.maxSize(max_grid_size); // chop domain up into boxes with length max_Grid_size
            dmap.define(grids); // create a processor distribution mapping given the BoxARray
        }

        // Add a simple geometry using EB2
        amrex::EB2::SphereIF sphere(domain_x/4, {domain_x/2,domain_y/2,domain_z/2}, false);
        auto gshop = amrex::EB2::makeShop(sphere);
        amrex::EB2::Build(gshop, geom, 0, 0);

        /**
        // volumes
        amrex::EB2::SphereIF sphere(domain_x/4, {domain_x/2,domain_y/2,domain_z/2}, false);
        amrex::EB2::BoxIF cube({0.,0.,0.}, {domain_x,domain_y,domain_z}, false);
        auto cubesphere = amrex::EB2::makeIntersection(sphere, cube);

        amrex::EB2::CylinderIF cylinder_x(0.25, 0, {0.0,0.0,0.0}, false);
        amrex::EB2::CylinderIF cylinder_y(0.25, 1, {0.0,0.0,0.0}, false);
        amrex::EB2::CylinderIF cylinder_z(0.25, 2, {0.0,0.0,0.0}, false);
        auto three_cylinders = amrex::EB2::makeUnion(cylinder_x, cylinder_y, cylinder_z);

        auto csg = amrex::EB2::makeDifference(cubesphere);
        auto gshop = amrex::EB2::makeShop(cubesphere);
        amrex::EB2::Build(gshop, geom, 0, 0);
        */

        // MultiFab
        amrex::MultiFab mf;
        {
            grids.maxSize(max_grid_size);

            std::unique_ptr<amrex::EBFArrayBoxFactory> factory = amrex::makeEBFabFactory(geom, grids, dmap, {2,2,2}, amrex::EBSupport::full);
            mf.define(grids, dmap, 1, 0, amrex::MFInfo(), *factory);
            mf.setVal(1.0);
        }

        // write to plt
        amrex::EB_WriteSingleLevelPlotfile("plt", mf, {"rho"}, geom, 0.0, 0);

    }
    amrex::Finalize();

    return 0;
}