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
set(AMREX_VERSION 24.12)
FetchContent_Declare(
    AMReX
    GIT_REPOSITORY https://github.com/AMReX-Codes/amrex.git
    GIT_TAG ${AMREX_VERSION}
#    GIT_SHALLOW TRUE
#    GIT_PROGRESS TRUE
)
set(AMReX_MPI OFF)
FetchContent_MakeAvailable(AMReX)

