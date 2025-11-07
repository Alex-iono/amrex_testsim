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
#include <AMReX_EBFabFactory.H>
#include <AMReX_EBSupport.H>
#include <AMReX_MLEBNodeFDLaplacian.H>
#include <AMReX_MultiFab.H>
#include <AMReX_REAL.H>
#include <AMReX_Vector.H>
#include <AMReX_iMultiFab.H>

#include <iostream>
#include <string>

//#include "interface.hpp"
#include "poisson.hpp"

using namespace amrex;

//AmrexPoisson::AmrexPoisson(const IOInterface& interface_ptr) : m_interface_ptr(interface_ptr){};
AmrexPoisson::AmrexPoisson(){};

void AmrexPoisson::generate(void){

    int n_cell = 64; //static_cast<int>(m_interface_ptr.safe_get<int64_t>("mesh.n_cells"));
    int max_grid_size = 32; // static_cast<int>(m_interface_ptr.safe_get<int64_t>("mesh.max_grid_size"));
    Real sphere1_q =  1.0; //static_cast<float>(m_interface_ptr.safe_get<Real>("solver.initial.sphere1_q"));
    Real sphere1_phi = 1.0; //static_cast<float>(m_interface_ptr.safe_get<Real>("solver.initial.sphere1_phi"));
    Real sphere2_q = -1.0; //static_cast<float>(m_interface_ptr.safe_get<Real>("solver.initial.sphere2_q"));
    Real sphere2_phi = -1.0; //static_cast<float>(m_interface_ptr.safe_get<Real>("solver.initial.sphere2_phi"));

    //int max_iter = m_interface_ptr.safe_get<int64_t>("solver.max_iter");
    //std::string plotfile_name = m_interface_ptr.safe_get<std::string>("geometry.name") + "_plt";

    double domain_x = 1e-2; //m_interface_ptr.safe_get<double>("geometry.domain.x_dim");
    double domain_y = 1e-2; //m_interface_ptr.safe_get<double>("geometry.domain.y_dim");
    double domain_z = 1e-2; //m_interface_ptr.safe_get<double>("geometry.domain.z_dim");

    {

        // Physical domain - rectangular box
        RealBox rb({0.,0.,0.}, {domain_x,domain_y,domain_z});
        Array<int,AMREX_SPACEDIM> is_periodic{false, false, false};
        Geometry::Setup(&rb, 0, is_periodic.data());
        Box domain(IntVect{0,0,0},
                    IntVect{n_cell-1,n_cell-1,n_cell-1});
        m_geometry.define(domain);
        m_grids.define(domain);                    // define the BoxArray to be a single grid
        m_grids.maxSize(max_grid_size);    // chop domain up into boxes with length max_Grid_size
        m_dmap.define(m_grids);                 // create a processor distribution mapping given the BoxARray

        // Adding spheres
        EB2::SphereIF sphere1(domain_x/12, {domain_x/2,domain_y/2,domain_z/4}, false);
        EB2::SphereIF sphere2(domain_x/12, {domain_x/2,domain_y/2,domain_z-domain_z/4}, false);
        auto two_spheres = EB2::makeUnion(sphere1, sphere2);
        auto gshop = EB2::makeShop(two_spheres);
        EB2::Build(gshop, m_geometry, 0, 0);
        std::cout << " Finished generating geometry " << std::endl;

        // Factory
        const EB2::IndexSpace& eb_is = EB2::IndexSpace::top();
        const EB2::Level& eb_level = eb_is.getLevel(m_geometry);
        EBFArrayBoxFactory factory(eb_level, m_geometry, m_grids, m_dmap, {1,1,1}, EBSupport::full);

        // Node based quantities
        const BoxArray& nba = amrex::convert(m_grids,IntVect::TheNodeVector());
        m_q.define(nba, m_dmap, 1, 1, MFInfo(), factory);
        m_phi.define(nba, m_dmap, 1, 1, MFInfo(), factory);
        m_mask.define(nba, m_dmap, 1, 1);
        m_mask.BuildMask(m_geometry.Domain(), m_geometry.periodicity(), 10, 11, 12, 1);
        // Cell center based quantities
        m_sigma.define(m_grids, m_dmap, 1, 1, MFInfo(), factory);
        m_plotfile.define(m_grids, m_dmap, 3, 1, MFInfo(), factory);

        // set initial simga distribution
        GpuArray<Real,3> dx = m_geometry.CellSizeArray();
        for(MFIter mfi(m_sigma); mfi.isValid(); ++mfi){

            const Box& v_bx = mfi.validbox();
            const Array4<Real>& mf_array_sigma = m_sigma.array(mfi);
            // assign cell centered sigmas
            ParallelFor(v_bx, [=] AMREX_GPU_DEVICE(int i, int j, int k){
                
                const RealArray center_pos({(i+0.5) * dx[0], (j+0.5) * dx[1], (k+0.5) * dx[2]});
                // assign cell centered sigma
                if (sphere1(center_pos)>0){          // in sphere1
                    mf_array_sigma(i,j,k) = 1e10;
                } else if (sphere2(center_pos)>0) {  // in sphere2
                    mf_array_sigma(i,j,k) = 1e10;
                } else {                                // outside spheres eps0
                    mf_array_sigma(i,j,k) = 8.85e-12;
                }
            });
        }
        // set initial q and phi distributions
        for(MFIter mfi(m_q); mfi.isValid(); ++mfi){

            const Box& t_bx = mfi.tilebox();
            const Array4<Real>& mf_array_q = m_q.array(mfi);
            const Array4<Real>& mf_array_phi = m_phi.array(mfi);
            const Array4<int>& mf_array_mask = m_mask.array(mfi);
        
            // assign nodal charges
            ParallelFor(t_bx, [=] AMREX_GPU_DEVICE(int i, int j, int k){
                const RealArray node_pos({i * dx[0], j* dx[1], k* dx[2]});
                // assign nodal charge
                if (sphere1(node_pos)>0){             // in sphere1
                    mf_array_q(i,j,k) = sphere1_q;
                    mf_array_phi(i,j,k) = sphere1_phi;
                    mf_array_mask(i,j,k) = 0;
                } else if (sphere2(node_pos)>0) {     // in sphere2
                    mf_array_q(i,j,k) = sphere2_q;
                    mf_array_phi(i,j,k) = sphere2_phi;
                    mf_array_mask(i,j,k) = 0;
                } else {                                // outside spheres
                    mf_array_q(i,j,k) = 0.0;
                    mf_array_phi(i,j,k) = 0.0;
                }
            });
        }

    }
}

void AmrexPoisson::solve(){
                
    bool agglomeration = false;
    bool consolidation = false;
    bool semicoarsening = false;
    int max_coarsening_level = 0;
    int max_semicoarsening_level = 0;
    int verbose = 2;
    Real reltol = 1e-6; //m_interface_ptr.safe_get<Real>("solver.rel_tol");
    // MLMG
    LPInfo info;
    info.setAgglomeration(agglomeration);
    info.setConsolidation(consolidation);
    info.setSemicoarsening(semicoarsening);
    info.setMaxCoarseningLevel(max_coarsening_level);
    info.setMaxSemicoarseningLevel(max_semicoarsening_level);
    
    // define array of LinOpBCType for domain boundary conditions
    MLNodeLaplacian linop ({m_geometry}, {m_grids}, {m_dmap}, info);
    linop.setDomainBC({AMREX_D_DECL(LinOpBCType::Dirichlet,
                                    LinOpBCType::Dirichlet,
                                    LinOpBCType::Dirichlet)},
                        {AMREX_D_DECL(LinOpBCType::Dirichlet,
                                    LinOpBCType::Dirichlet,
                                    LinOpBCType::Dirichlet)});
    linop.setOversetMask(0, m_mask);
    //for (int ilev = 0; ilev <= max_level; ++ilev) {
    linop.setSigma(0, m_sigma);
    //}

    MLMG mlmg(linop);
    mlmg.setMaxIter(100);
    mlmg.setMaxFmgIter(0);
    mlmg.setVerbose(verbose);
    mlmg.setBottomVerbose(verbose);

    mlmg.solve({&m_phi}, {&m_q}, reltol, 0.0);

};

void AmrexPoisson::postprocess(){

    // store plotfile variables; sigma, q and phi
    MultiFab::Copy(m_plotfile,m_sigma,0,0,1,1);
    average_node_to_cellcenter(m_plotfile, 1, m_q, 0, 1);
    average_node_to_cellcenter(m_plotfile, 2, m_phi, 0, 1);
    EB_WriteSingleLevelPlotfile("plt001", m_plotfile, {"sigma","q","phi"}, m_geometry, 0.0, 0);
    
};

