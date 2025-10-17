# standard --------------------------------------------------------
cmake_minimum_required(VERSION 3.14)

project(
    Manosim
    VERSION 1.0
    DESCRIPTION "A examplary setup for a c++ application." 
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# -----------------------------------------------------------------

# tests -----------------------------------------------------------
#include(FetchContent)
#FetchContent_Declare(
#  googletest
#  URL https://github.com/google/googletest/archive/bb9216085fbbf193408653ced9e73c61e7766e80.zip
#)
#FetchContent_MakeAvailable(googletest)
# -----------------------------------------------------------------

add_executable(main main.cpp)
#target_link_libraries(main PUBLIC main)
target_include_directories(main PUBLIC "${PROJECT_BINARY_DIR}")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
