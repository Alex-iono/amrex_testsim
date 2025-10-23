# Extends top level CMakeLists

# Get all resources from this folder
file(GLOB HeaderFiles CONFIGURE_DEPENDS "*.h" "*.hpp")
file(GLOB SourceFiles CONFIGURE_DEPENDS "*.cpp")

# Add them to a source library
add_library(Source
    STATIC
    ${HeaderFiles}
    ${SourceFiles}
)