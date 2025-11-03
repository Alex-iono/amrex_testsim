#include <AMReX.H>
#include <AMReX_ParmParse.H>
#include <AMReX_EBMultiFabUtil.H>
#include <AMReX_EB2.H>
#include <AMReX_EB2_IF.H>
#include <AMReX_MLEBABecLap.H>
#include <AMReX_MLNodeLaplacian.H>
#include <AMReX_PlotFileUtil.H>
#include <AMReX_MultiFabUtil.H>
#include <AMReX_MLMG.H>
#include "AMReX_EBFabFactory.H"
#include "AMReX_EBSupport.H"
#include "AMReX_MultiFab.H"
#include "AMReX_REAL.H"
#include "AMReX_Vector.H"

#include "interface.hpp"
#include "mesh.hpp"

#include <cstdint>
#include <iostream>
#include <string>

using namespace amrex;

Mesh::Mesh(const IOInterface& interface_ptr) : m_interface_ptr(interface_ptr){};

void Mesh::generate(void){

    int n_cell = static_cast<int>(m_interface_ptr.safe_get<int64_t>("mesh.n_cells"));
    int max_grid_size = static_cast<int>(m_interface_ptr.safe_get<int64_t>("mesh.max_grid_size"));
    Real reltol = m_interface_ptr.safe_get<Real>("solver.rel_tol");
    int max_iter = m_interface_ptr.safe_get<int64_t>("solver.max_iter");
    std::string plotfile_name = m_interface_ptr.safe_get<std::string>("geometry.name") + "_plt";

    double domain_x = m_interface_ptr.safe_get<double>("geometry.domain.x_dim");
    double domain_y = m_interface_ptr.safe_get<double>("geometry.domain.y_dim");
    double domain_z = m_interface_ptr.safe_get<double>("geometry.domain.z_dim");

    // AMREX
    int amrex_argc = 1; // to prevent amrex from trying to parse the program input file
    char** amrex_argv = m_interface_ptr.m_argv;
    Initialize(amrex_argc, amrex_argv);
    {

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
        std::cout << " Finished generating geometry " << std::endl;
        const EB2::IndexSpace& eb_is = EB2::IndexSpace::top();
        const EB2::Level& eb_level = eb_is.getLevel(m_geometry);

        // MultiFab
        amrex::GpuArray<amrex::Real,3> dx = m_geometry.CellSizeArray();
        grids.maxSize(max_grid_size);

        // EBFArrayBoxFactory factory = makeEBFabFactory(m_geometry, grids, dmap, {2,2,2}, EBSupport::full);
        EBFArrayBoxFactory factory(eb_level, m_geometry, grids, dmap, {2,2,2}, EBSupport::full);

        // Node based 
        const BoxArray& nba = amrex::convert(grids,IntVect::TheNodeVector());
        MultiFab q(nba, dmap, 1, 0, MFInfo(), factory);
        MultiFab phi(nba, dmap, 1, 0, MFInfo(), factory);
        phi.setVal(0.0);
        // center based
        MultiFab sigma(grids, dmap, 1, 1, MFInfo(), factory);

        for(amrex::MFIter mfi(q); mfi.isValid(); ++mfi){

            const amrex::Box& v_bx = mfi.validbox();
            const amrex::Array4<amrex::Real>& mf_array_sigma = sigma.array(mfi);
            // assign cell centered sigmas
            amrex::ParallelFor(v_bx, [=] AMREX_GPU_DEVICE(int i, int j, int k){
                
                const RealArray center_pos({(i+0.5) * dx[0], (j+0.5) * dx[1], (k+0.5) * dx[2]});
                // assign cell centered sigma
                if (sphere1(center_pos)>0){          // in sphere1
                    mf_array_sigma(i,j,k) = 5.8e7;
                } else if (sphere2(center_pos)>0) {  // in sphere2
                    mf_array_sigma(i,j,k) = 5.8e7;
                } else {                        // outside spheres
                    mf_array_sigma(i,j,k) = 1e-10;
                }
            });

            const Box& t_bx = mfi.tilebox();
            const amrex::Array4<amrex::Real>& mf_array_q = q.array(mfi);
            // assign nodal charges
            amrex::ParallelFor(v_bx, [=] AMREX_GPU_DEVICE(int i, int j, int k){
                const RealArray node_pos({i * dx[0], j* dx[1], k* dx[2]});
                // assign nodal charge
                if (sphere1(node_pos)>0){          // in sphere1
                    mf_array_q(i,j,k) = 10.0;
                } else if (sphere2(node_pos)>0) {  // in sphere2
                    mf_array_q(i,j,k) = -10.0;
                } else {                        // outside spheres
                    mf_array_q(i,j,k) = 0.0;
                }
            });
        }
                
        //Vector<MultiFab> sigma;
        bool agglomeration = false;
        bool consolidation = false;
        bool semicoarsening = false;
        int max_coarsening_level = 0;
        int max_semicoarsening_level = 0;
        // MLMG
        int max_level = 0;
        int verbose = 1;
        int bottom_verbose = 1;
        int max_fmg_iter = 0;
        LPInfo info;
        info.setAgglomeration(agglomeration);
        info.setConsolidation(consolidation);
        info.setSemicoarsening(semicoarsening);
        info.setMaxCoarseningLevel(max_coarsening_level);
        info.setMaxSemicoarseningLevel(max_semicoarsening_level);
        
        MLEBABecLap mlebabec ({m_geometry},{grids},{dmap},info,{&factory});
        // define array of LinOpBCType for domain boundary conditions
        MLNodeLaplacian linop ({m_geometry}, {grids}, {dmap}, info);
        linop.setDomainBC({AMREX_D_DECL(LinOpBCType::Dirichlet,
                                        LinOpBCType::Dirichlet,
                                        LinOpBCType::Dirichlet)},
                            {AMREX_D_DECL(LinOpBCType::Dirichlet,
                                        LinOpBCType::Dirichlet,
                                        LinOpBCType::Dirichlet)});

        //for (int ilev = 0; ilev <= max_level; ++ilev) {
        linop.setSigma(0, sigma);
        //}
        MLMG mlmg(linop);
        mlmg.setMaxIter(max_iter);
        mlmg.setMaxFmgIter(max_fmg_iter);
        mlmg.setVerbose(verbose);
        mlmg.setBottomVerbose(bottom_verbose);

        mlmg.solve({&phi}, {&q}, reltol, 0.0);
        

        // store plotfile variables; q and phi
        MultiFab plotfile_mf(grids, dmap, 3, 0, MFInfo(), factory);
        //MultiFab::Copy(plotfile_mf,q,0,0,1,0);
        MultiFab::Copy(plotfile_mf,sigma,0,0,1,0);
        average_node_to_cellcenter(plotfile_mf, 1, q, 0, 1);
        average_node_to_cellcenter(plotfile_mf, 2, phi, 0, 1);
        //MultiFab::Copy(plotfile_mf,phi,0,0,1,0);
        //MultiFab::Copy(plotfile_mf,  solution[0],0,0,1,0);
        EB_WriteSingleLevelPlotfile("plt001", plotfile_mf, {"sigma","q","phi"}, m_geometry, 0.0, 0);
    }
    Finalize();
};

