#pragma once

#include <AMReX_MLMG.H>

#include "AMReX_BoxArray.H"
#include "AMReX_MultiFab.H"
#include "interface.hpp"


class AmrexPoisson{
public:
    const IOInterface& m_interface_ptr;

    explicit AmrexPoisson(const IOInterface& interface_ptr);

    void generate ();

    void solve ();

    void postprocess ();

private:

    // Solver objects
    amrex::BoxArray m_grids;
    amrex::Geometry m_geometry;
    amrex::DistributionMapping m_dmap;
    //amrex::EBFArrayBoxFactory factory;
    // Poisson objects
    amrex::MultiFab m_q;
    amrex::MultiFab m_phi;
    amrex::MultiFab m_sigma;
    amrex::MultiFab m_plotfile;



    
};