
[<img src="./docs/pictures/C++_logo.png" width="200"/>](./docs/pictures/C++_logo.png)
# Repo for code snippets

This repository contains my attempt of an example setup for a cross-platform compilable c++ project.
It uses `Cmake`in combination with the `gcc` compiler. Clone the repository with:

```
git clone ...
```

This project anticipates the compiler location to be at '/usr/bin/g++'. Check your systems `g++` location by running:

```
which g++
```

Further check that you have `cmake` installed on your machine:

```
cmake --version
```

Ther required cmake version, as of now, is 3.14 or higher (should be pre-installed on IPP horizon machines).


## Setup in VS Codium

This repo comes with a dedicated `.vscode` folder that should enable an out of the box development automization using VS Codium with the following extensions:

[<img src="./docs/pictures/codium_extensions.png" width="200"/>](./docs/pictures/codium_extensions.png.png)


## (Optional) Manual CMake commands

If you are planning to compile this project in a different environment or you experience problems with the build automation of VS codium from above, you can also compile the project with `cmake` in the terminal (make sure cmake is installed on your machine first):


```
cmake -B build
cmake --build build --clean-first
```

This should initialize the build directory and compile the project accoring to the specifications made in the top level `CMakeLists.txt`. The default name of the compiled project executable is `main`.


## TODO: test setup on Mac