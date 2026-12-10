<<<<<<< HEAD
# EigenMesh

![Screenshot](snapshot.jpg)

## Requirements

- CMake ≥ 3.25
- Ninja
- C++20 compiler (on Windows: MSVC / Visual Studio 2022)
- Qt 6 with the Widgets, OpenGL and OpenGLWidgets modules
- Eigen is included as a Git submodule

## Cloning

```sh
git clone --recursive https://github.com/sgtPepper815/EigenMesh.git
```

If you cloned without `--recursive`:

```sh
git submodule update --init
```

## Finding Qt

CMake needs to find your Qt installation. Any one of the following works:

- **Automatically:** Qt from a package manager (Linux, e.g. `qt6-base-dev`) or Qt's
  `bin` directory on the `PATH` (Windows) is found without further configuration.
- **Qt Creator / Visual Studio with the Qt extension:** select a Qt kit or version in the IDE.
- **On the command line:** pass `-DCMAKE_PREFIX_PATH=<Qt path>` when configuring,
  e.g. `C:/Qt/6.11.1/msvc2022_64`.
- **Via the `QT_ROOT` environment variable:** used by the `windows-debug` preset
  (see below). If it is not set, CMake falls back to its automatic search.

## Building (Windows)

From an *x64 Native Tools Command Prompt for VS 2022* (or directly in Visual Studio):

```sh
cmake --preset windows-debug
cmake --build build/debug
```

Or without the preset:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.11.1/msvc2022_64
cmake --build build
```

## Building (Linux / macOS)

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

If Qt is not found automatically, add `-DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/<platform>`.

## Running

The application loads `resources/styles/dark.qss` relative to the working directory,
so run it from the build directory (the resources are copied there during the build).

On Windows the Qt DLLs must be found: either add the `bin` directory of your Qt
installation to the `PATH`, or run `windeployqt` on the generated `EigenMesh.exe`.
=======

![Preview](snapshot.jpg)

# EigenMesh

A C++ application for interactive 3D mesh editing and spectral geometry processing, exploring the intersection of linear algebra, functional analysis, discrete differential geometry, and computer graphics.

## Features

- Interactive 3D mesh visualization
- Discrete graph Laplacian construction
- Laplacian mesh smoothing
- Geometric noise generation and reduction
- Interactive parameter controls

## Planned Features

- Laplacian eigenvalue and eigenvector computation
- Eigenfunction visualization
- Spectral mesh decomposition and filtering
- Frequency-domain mesh deformation
- Discrete Laplace–Beltrami operator
- Mesh import and export

## Tech Stack

- **C++20** — Core implementation
- **OpenGL 4.1** — Real-time rendering
- **GLSL** — Shader programming
- **Qt 6** — Graphical user interface
- **Eigen** — Linear algebra and numerical computations
- **CMake** — Build system

## Project Motivation

EigenMesh is a personal research and learning project focused on understanding and implementing the mathematical foundations of spectral geometry processing from scratch.

The goal is to bridge abstract mathematical theory and practical computer graphics through independent algorithm development and interactive visualization.

## Status

🚧 Currently under active development.
>>>>>>> b1c440bbe63778b91cbf868fb1d1e96032d51816
