# Extends top level CMakeLists
cmake_minimum_required(VERSION 3.15)

# Get all resources from this folder
file(GLOB HeaderFiles CONFIGURE_DEPENDS "*.h")
file(GLOB SourceFiles CONFIGURE_DEPENDS "*.cpp")

# Add them to a static library
add_library(Lib
    STATIC
    ${HeaderFiles}
    ${SourceFiles}
)