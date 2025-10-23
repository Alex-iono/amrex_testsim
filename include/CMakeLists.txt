# Extends top level CMakeLists

# Fetch external sources -----------------------------------
include(FetchContent)

# Eigen https://eigen.tuxfamily.org/index.php?title=Main_Page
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

# AMREXs ----------------------------------------------
set(AMREX_VERSION 25.10)
FetchContent_Declare(
    AMReX
    GIT_REPOSITORY https://github.com/AMReX-Codes/amrex.git
    GIT_TAG ${AMREX_VERSION}
    #GIT_SHALLOW TRUE
    #GIT_PROGRESS TRUE
)
set(AMReX_SPACEDIM 3)
set(AMReX_MPI OFF)
set(BUILD_TESTING OFF)
set(AMReX_PARTICLES OFF)

set(AMReX_EB ON)
set(AMReX_BUILD_SHARED_LIBS ON)
#set(AMReX_AMR_CORE ON)
#set(AMReX_AMR ON)
#set(AMReX_BASE ON)
#set(AMReX_LINEAR_SOLVERS ON)
#set(AMReX_PARTICLES OFF)
#set(AMReX_PRECISION DOUBLE)
#set(AMReX_ASSERTIONS OFF)
#set(AMReX_EXPORT_DYNAMIC OFF)
#set(AMReX_LINEAR_SOLVERS_INCFLO OFF)
FetchContent_MakeAvailable(AMReX)
