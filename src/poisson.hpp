#pragma once

#include <AMReX_MLMG.H>
#include <AMReX_BoxArray.H>
#include <AMReX_MultiFab.H>
#include <AMReX_iMultiFab.H>

//#include "interface.hpp"

/**
 * @class AmrexPoisson
 * @brief A wrapper class for solving Poisson equations using AMReX data structures and solvers.
 *
 * This class encapsulates AMReX's Poisson solver setup and operations,
 * including grid generation, equation solving, and post-processing of results.
 * It interacts with an external I/O interface for configuration and data exchange.
 */
class AmrexPoisson{
public:

    /**
     * @brief Constructs an AmrexPoisson solver using the provided I/O interface.
     *
     * @param interface_ptr Reference to an IOInterface object that provides input/output and setup data.
     */
    explicit AmrexPoisson();
    //explicit AmrexPoisson(const IOInterface& interface_ptr);


    /**
     * @brief Generates the AMReX data structures required for the Poisson solve.
     *
     * This typically involves initializing the computational grids,
     * geometry, and MultiFab objects used by the solver.
     */
    void generate ();

    /**
     * @brief Executes the Poisson solver.
     *
     * Solves the discretized Poisson equation using AMReX’s multilevel multigrid (MLMG) solver.
     * The solution is stored internally in the appropriate MultiFab object.
     */
    void solve ();

    /**
     * @brief Performs post-processing on the solver results.
     *
     * This may include normalization, diagnostics, writing output files,
     * or preparing data for visualization.
     */
    void postprocess ();

private:

    /**
     * @brief Reference to the external I/O interface.
     *
     * The interface provides configuration, parameters, and possibly boundary
     * conditions or field data required for the Poisson solver setup.
     */
    //const IOInterface& m_interface_ptr;

    /** @brief Grid layout defining the decomposition of the computational domain. */
    amrex::BoxArray m_grids;
    /** @brief Geometric information about the computational domain. */
    amrex::Geometry m_geometry;
    /** @brief Describes how data is distributed across parallel processes. */
    amrex::DistributionMapping m_dmap;
    
    // Poisson objects div( sigma * grad( phi )) = q
    amrex::iMultiFab m_mask;
    /** @brief Source term (right-hand side / charge density) of the Poisson equation. */
    amrex::MultiFab m_q;
    /** @brief Solution field of the Poisson equation. */
    amrex::MultiFab m_phi;
    /** @brief Coefficient field (e.g., variable conductivity) for the Poisson operator. */
    amrex::MultiFab m_sigma;
    /** @brief Data container used for generating output or plot files. */
    amrex::MultiFab m_plotfile;

};