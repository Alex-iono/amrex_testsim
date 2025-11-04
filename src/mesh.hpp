#pragma once

#include <AMReX_MLMG.H>

#include "AMReX_BoxArray.H"
#include "AMReX_MultiFab.H"
#include "interface.hpp"


class Mesh{
public:
    const IOInterface& m_interface_ptr;

    explicit Mesh(const IOInterface& interface_ptr);

    void generate ();

    void solve ();

private:

    // input - mesh
    double m_domain_x;
    double m_domain_y;
    double m_domain_z;
    int m_max_grid_size;
    int m_cells;
    // input -solver
    amrex::Real m_rel_tol;
    int m_max_iter;

    // Solver objects
    amrex::BoxArray m_grids;
    amrex::Geometry m_geometry;
    amrex::DistributionMapping m_dmap;
    // Poisson objects
    amrex::MultiFab m_q;
    amrex::MultiFab m_phi;
    amrex::MultiFab m_sigma;



    
};