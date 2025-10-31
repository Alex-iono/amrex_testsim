#include "AMReX_MLNodeLaplacian.H"
#include "interface.hpp"
#include "mesh.hpp"

#include <string>

using namespace amrex;

Mesh::Mesh(const IOInterface& interface_ptr) : m_interface_ptr(interface_ptr){};

void Mesh::generate(void){

    int n_cell = static_cast<int>(m_interface_ptr.safe_get<int64_t>("mesh.n_cells"));
    int max_grid_size = static_cast<int>(m_interface_ptr.safe_get<int64_t>("mesh.max_grid_size"));
    std::string plotfile_name = m_interface_ptr.safe_get<std::string>("geometry.name") + "_plt";

    double domain_x = m_interface_ptr.safe_get<double>("geometry.domain.x_dim");
    double domain_y = m_interface_ptr.safe_get<double>("geometry.domain.y_dim");
    double domain_z = m_interface_ptr.safe_get<double>("geometry.domain.z_dim");

    // AMREX
    int amrex_argc = 1; // to prevent amrex from trying to parse the program input file
    char** amrex_argv = m_interface_ptr.m_argv;
    Initialize(amrex_argc, amrex_argv);

    BoxArray grids;
    DistributionMapping dmap;
    {
        // Physical domain - rectangular box
        RealBox rb({0.,0.,0.}, {domain_x,domain_y,domain_z});
        Array<int,AMREX_SPACEDIM> is_periodic{false, false, false};
        Geometry::Setup(&rb, 0, is_periodic.data());
        Box domain(IntVect{0,0,0},
                    IntVect{n_cell-1,n_cell-1,n_cell-1});
        m_geometry.define(domain);
        // meshing (?)
        grids.define(domain); // define the BoxArray to be a single grid
        grids.maxSize(max_grid_size); // chop domain up into boxes with length max_Grid_size
        dmap.define(grids); // create a processor distribution mapping given the BoxARray
    }

    // Add a simple geometry using EB2
    EB2::SphereIF sphere1(domain_x/8, {domain_x/2,domain_y/2,domain_z/4}, false);
    EB2::SphereIF sphere2(domain_x/8, {domain_x/2,domain_y/2,domain_z-domain_z/4}, false);
    auto two_spheres = EB2::makeUnion(sphere1, sphere2);
    auto gshop = EB2::makeShop(two_spheres);
    EB2::Build(gshop, m_geometry, 0, 0);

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
    {
        grids.maxSize(max_grid_size);

        std::unique_ptr<EBFArrayBoxFactory> factory = makeEBFabFactory(m_geometry, grids, dmap, {2,2,2}, EBSupport::volume);
        m_multifab.define(grids, dmap, 1, 0, MFInfo(), *factory);
        m_multifab.setVal(1.0);
    }

    // NODAL POISSON
    Vector<MultiFab> solution;
    Vector<MultiFab> rhs;

    LPInfo info;
    /*
    info.setAgglomeration(agglomeration);
    info.setConsolidation(consolidation);
    info.setSemicoarsening(semicoarsening);
    info.setMaxCoarseningLevel(max_coarsening_level);
    info.setMaxSemicoarseningLevel(max_semicoarsening_level);
    */
    //MLNodeLaplacian linop = MLNodeLaplacian(m_geometry, grids, dmap, info);

    EB_WriteSingleLevelPlotfile(plotfile_name, m_multifab, {"test"}, m_geometry, 0.0, 0);
    Finalize();
};

