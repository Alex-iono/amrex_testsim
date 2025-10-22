# Extends top level CMakeLists

# Get all resources from this folder
file(GLOB HeaderFiles CONFIGURE_DEPENDS "*.h" "*.hpp")
file(GLOB SourceFiles CONFIGURE_DEPENDS "*.cpp")

# Add them to a static library
add_library(Lib
    STATIC
    ${HeaderFiles}
    ${SourceFiles}
)