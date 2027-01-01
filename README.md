# RealEngine: A Vulkan-based engine-like library

[![CMake build](https://github.com/ZADNE/RealEngine/actions/workflows/build.yml/badge.svg)](https://github.com/ZADNE/RealEngine/actions/workflows/build.yml)
[![C++ Core Guidelines](https://github.com/ZADNE/RealEngine/actions/workflows/cpp-core-guidelines.yml/badge.svg)](https://github.com/ZADNE/RealEngine/actions/workflows/cpp-core-guidelines.yml)
[![Formatting](https://github.com/ZADNE/RealEngine/actions/workflows/formatting.yml/badge.svg)](https://github.com/ZADNE/RealEngine/actions/workflows/formatting.yml)

## Features:

* A set of __convenient__ classes to ease __Vulkan rendering__
* __Codegen to access SPIR-V__ of shaders and to __call GLSL functions from C++__
* __Hot reload of shaders__ from source files in non-release builds
* __Packaged and encrypted runtime data__ in release builds
* Handling of mouse & keyboard input
* Simulation speed decoupled from variable frame rate
* A system of rooms / scenes / worlds with well defined transitions
* Supports Windows (MSVC, Clang) and Linux (Clang)

## Design goals:

* A lightweight library, not a full-fledged engine with all sorts of subsystems
* As little runtime overhead as possible
* A modern type-safe C++23 library with module interface, following [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
* Doxygen-documented at least at class level

## The library was used to develop:

#### [RealWorld](https://github.com/ZADNE/RealWorld): A real-time tile-based game world simulation demo

![RealWorld](readme_img/realworld.png)

#### [Meadow](https://github.com/ZADNE/Meadow): A real-time grass rendering demo

![Meadow](readme_img/meadow.png)

#### [Waves](https://github.com/ZADNE/Waves): A Fresnel equations visualizer

![Waves](readme_img/waves.png)

## The following libraries must be installed to build:

* [SDL3](https://github.com/libsdl-org/SDL) (for user input and window creation)
* [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf) (for font rasterization)
* [Vulkan 1.4 SDK](https://www.lunarg.com/vulkan-sdk/) (for GPU-accelerated rendering and compute)

See documentation on ![how to set up a project using RealEngine](https://github.com/ZADNE/RealEngine/blob/main/doc/HowToSetUpProject.md).