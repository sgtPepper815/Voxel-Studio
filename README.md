
# VoxelStudio

A Qt 6 / OpenGL voxel editor.

![Screenshot](snapshot.jpg)

## Requirements

- Windows x64 with Visual Studio 2022 or newer (MSVC, C++20)
- CMake 3.25 or newer
- Ninja
- Qt 6 for MSVC 2022 x64 (modules: Widgets, OpenGL, OpenGLWidgets)
- Internet access on first configure (GLM and GoogleTest are fetched automatically)

## Build

1. Set `QT_ROOT` to your Qt installation, e.g.

   ```powershell
   setx QT_ROOT "C:\Qt\6.11.1\msvc2022_64"
   ```

2. Open a **x64 Native Tools Command Prompt** for Visual Studio (or open the folder in Visual Studio) and run:

   ```powershell
   git clone https://github.com/sgtPepper815/Voxel-Studio.git
   cd Voxel-Studio
   cmake --preset windows-debug
   cmake --build build/debug
   ```

## Run

The Qt DLLs must be found at runtime. Either add `%QT_ROOT%\bin` to `PATH`, or deploy them next to the executable:

```powershell
%QT_ROOT%\bin\windeployqt.exe build\debug\VoxelStudio.exe
```

## Tests

```powershell
ctest --test-dir build/debug
```
=======

![Preview](snapshot.jpg)


# VoxelStudio

VoxelStudio is an interactive 3D voxel visualization application built with modern C++, Qt and OpenGL.

The project explores procedural geometry generation, real-time rendering and volume visualization.

## Features

- Instanced voxel rendering
- Procedural sphere generation
- Adjustable voxel grid resolution and geometry parameters
- Interactive orbit camera with zoom
- Configurable ambient and diffuse lighting
- Interactive color and light direction controls
- Dynamic GPU buffer updates
- Unit tests for the voxel grid

## Technologies

- C++20
- Qt 6 Widgets
- OpenGL 4.1 Core
- GLM
- CMake
- Google Test

## Architecture

The application separates scene management, voxel data, procedural geometry generation, rendering and user interface into independent components.

## Roadmap

- Additional procedural shapes
- Rendering performance optimizations
- Interactive cross-section visualization
- Volume rendering

## Status

Currently under active development as a personal computer graphics project.
