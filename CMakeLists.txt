# This is a minimal CMake build descritpion. Further information at:
# https://cmake.org/cmake/help/latest/guide/tutorial/Getting%20Started%20with%20CMake.html

# standard preamble -----------------------------------------------
cmake_minimum_required(VERSION 3.11)

project(
    Testsim
    VERSION 1.0
    DESCRIPTION "This is the test for a PIC simultation setup with AMReX." 
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(CXX_STANDARD 20)

# enable cross compile
#if(CMAKE_HOST_UNIX)
#    message(STATUS "Compiling with g++ on Linux")
#set(CMAKE_CXX_COMPILER "/usr/bin/clang")
#endif()

#set(CMAKE_CXX_COMPILER g++)

# tests -----------------------------------------------------------
#include(FetchContent)
#FetchContent_Declare(
#  googletest
#  URL https://github.com/google/googletest/archive/bb9216085fbbf193408653ced9e73c61e7766e80.zip
#)
#FetchContent_MakeAvailable(googletest)
# -----------------------------------------------------------------

# fetch and build external libraries ------------------------------
add_subdirectory(include)

# adding sourcefiles as static library 'Source' -------------------
file(GLOB_RECURSE Sources src/*.cpp src/*.h src/*.hpp)
# adding executables ----------------------------------------------
add_executable(${PROJECT_NAME} ${Sources})

# linking with libraries ------------------------------------------
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        tomlplusplus::tomlplusplus
        AMReX::amrex
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
