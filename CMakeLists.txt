# This is a minimal CMake build descritpion. Further information at:
# https://cmake.org/cmake/help/latest/guide/tutorial/Getting%20Started%20with%20CMake.html

# standard preamble -----------------------------------------------
cmake_minimum_required(VERSION 3.11)

project(
    Manosim
    VERSION 1.0
    DESCRIPTION "A examplary setup for a c++ application." 
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# tests -----------------------------------------------------------
#include(FetchContent)
#FetchContent_Declare(
#  googletest
#  URL https://github.com/google/googletest/archive/bb9216085fbbf193408653ced9e73c61e7766e80.zip
#)
#FetchContent_MakeAvailable(googletest)
# -----------------------------------------------------------------

# including external libraries ---------------------------------------
add_subdirectory(include)

# adding sourcefiles as static library ----------------------------
add_subdirectory(src)

# adding executables ----------------------------------------------
add_executable(Main)
target_sources(Main
    PRIVATE
        main.cpp
)

# linking with libraries ------------------------------------------
target_link_libraries(Main
    PRIVATE
        Lib
        # external
        Eigen3::Eigen
        AMReX::amrex_3d
        #OpenMP::OpenMP_CXX
        #gmsh::api::gmsh.h
)
#target_include_directories(main PUBLIC "${PROJECT_BINARY_DIR}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
