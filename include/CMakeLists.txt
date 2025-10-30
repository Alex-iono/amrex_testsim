# Extends top level CMakeLists
# Fetch external sources -----------------------------------
include(FetchContent)

# Eigen ####################################################
set(EIGEN_VERSION 5.0.0)
FetchContent_Declare(
    Eigen
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen
    GIT_TAG ${EIGEN_VERSION}
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
#set(BUILD_TESTING OFF)
set(EIGEN_BUILD_EXAMPLES OFF)
set(EIGEN_BUILD_TESTING OFF)
set(EIGEN_MPL2_ONLY ON)
set(EIGEN_BUILD_PKGCONFIG OFF)
set(EIGEN_BUILD_DOC OFF)
FetchContent_MakeAvailable(Eigen)

# TOML #####################################################
set(TOML_VERSION v3.4.0)
include(FetchContent)
FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG ${TOML_VERSION}
)
FetchContent_MakeAvailable(tomlplusplus)

# AMREXs #####################################################
set(AMREX_VERSION 25.10)
FetchContent_Declare(
    AMReX
    GIT_REPOSITORY https://github.com/AMReX-Codes/amrex.git
    GIT_TAG ${AMREX_VERSION}
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
set(AMReX_SPACEDIM 3)
set(AMReX_MPI ON)
set(AMReX_OMP OFF)
#set(BUILD_TESTING OFF)
#set(AMReX_PARTICLES OFF)
#set(AMReX_LINEAR_SOLVERS_INCFLO OFF)
set(AMReX_EB ON)
set(AMReX_PLOTFILE_TOOLS ON)
FetchContent_MakeAvailable(AMReX)
