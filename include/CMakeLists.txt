# Extends top level CMakeLists
cmake_minimum_required(VERSION 3.15)

include(FetchContent)
# Fetch external libraries -----------------------------------

# Eigen https://eigen.tuxfamily.org/index.php?title=Main_Page
FetchContent_Declare(
    Eigen
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
    GIT_TAG master
    GIT_SHALLOW TRUE
    GIT_PROGRESS TRUE
)
set(BUILD_TESTING OFF)
set(EIGEN_BUILD_TESTING OFF)
set(EIGEN_MPL2_ONLY ON)
set(EIGEN_BUILD_PKGCONFIG OFF)
set(EIGEN_BUILD_DOC OFF)
FetchContent_MakeAvailable(Eigen)

# GMSH
#FetchContent_Declare(
#    gmsh
#    GIT_REPOSITORY https://gitlab.onelab.info/gmsh/gmsh.git
#    GIT_TAG master
#    GIT_SHALLOW TRUE
#    GIT_PROGRESS TRUE
#)
#set(DEFAULT OFF)
#set(ENABLE_POST ON)
#set(ENABLE_PARSERS ON)
#set(BUILD_LIB ON)
#FetchContent_MakeAvailable(gmsh)
