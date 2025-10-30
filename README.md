
[<img src="./docs/pictures/C++_logo.png" width="200"/>](./docs/pictures/C++_logo.png)
# Repo for code snippets

This repository contains my attempt of an example setup for a cross-platform compilable c++ project.
It uses `Cmake`in combination with the `gcc` compiler. Clone the repository with:

```
git clone ...
```

## Prerequisits

This project is tested with the `g++` compiler at the default system location '/usr/bin/g++'. Check if your systems has `g++` installed in this location by executing:

```
which g++
```

Further check that you have `cmake` installed on your machine:

```
cmake --version
```

Ther required cmake version, as of now, is 3.15 or higher (should be pre-installed on IPP horizon machines). Youre machine should also have the `openMPI` library installed.

### Installation under Mac

If you are using a Mac those dependencies can be conveniently installed with the `homebrew` package manager:

```
brew install g++
brew install cmake
brew install open-mpi
```

## Compiling the project using CMake

If you are planning to compile this project in a different environment or you experience problems with the build automation of VS codium from above, you can also compile the project with `cmake` in the terminal (make sure cmake is installed on your machine first):


```
cmake -B build
cmake --build build --clean-first
```

This should initialize the build directory and compile the project accoring to the specifications made in the top level `CMakeLists.txt`. The default name of the compiled project executable is `main`.


## [Code documentation](https://algl.pages.mpcdf.de/cpp-snippets/)

This repository uses a gitlab CICD pipeline in combination with doxygen and GitlabPages in order to automatically host a [Code Documentation Website](https://algl.pages.mpcdf.de/cpp-snippets/) .When you have access to this repository, you should also be able to access this page.

The very same documentation can be locally build when in the top level directory using:

```
doxygen docs/Doxyfile
```

Which should result in the generation of a `latex` and `html` version of the documentation in respective folders within the `docs` folder.



## Development setup in VS Codium

This repo comes with a dedicated `.vscode` folder that should enable an out of the box development automization using VS Codium with the following extensions:

[<img src="./docs/pictures/codium_extensions.png" width="200"/>](./docs/pictures/codium_extensions.png)

When installing those extensions on the horizon machine you will most likely encounter a weird behaviour of `clangd`, marking stdlib headers as unknown:

[<img src="./docs/pictures/clangd_bug.png" width="400"/>](./docs/pictures/clangd_bug.png)

This error results from the weird standard installation path of clangd under VScodium somewhere on your system, where it cannot detect any library files. It can be resolved by updating the installation path settings of `clangd` in the extensions menu or simply copy and pasting this:

```
    "clangd.path": "/usr/bin/clangd",
    "cmake.options.statusBarVisibility": "visible"
```

In your codium `settings.json`, which you can access easily by pressing CTRL+SHIFT+P and entering "settings" in the search bar.

