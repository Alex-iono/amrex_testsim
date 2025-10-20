# extends top level CMakeLists

# get all source files in this folder
file(GLOB Libfiles CONFIGURE_DEPENDS "*.h" "*.cpp")

# add them as static library
add_library(Lib
    STATIC
    ${Libfiles}
)