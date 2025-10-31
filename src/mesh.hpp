#pragma once

#include <AMReX.H>
#include <AMReX_Geometry.H>
#include <AMReX_MultiFab.H>
#include <AMReX_DistributionMapping.H>
#include <AMReX_EB2.H>
#include <AMReX_EB2_IF.H>
#include <AMReX_EB2_IF_Union.H>
#include <AMReX_PlotFileUtil.H>

#include "interface.hpp"

class Mesh{
public:
    const IOInterface& m_interface_ptr;
    amrex::Geometry m_geometry;
    amrex::MultiFab m_multifab;

    explicit Mesh(const IOInterface& interface_ptr);

    void generate(void);
    
};