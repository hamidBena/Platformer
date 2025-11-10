# GEMINI.md: Project Platformer

This document provides a comprehensive overview of the Platformer project for Gemini, outlining its purpose, architecture, and development guidelines.

## Project Overview

This is a 2D platformer game being developed in C++. It uses the SFML library for handling graphics, windowing, and user input. The project is in an early stage of development.

*   **Primary Language:** C++ (C++23 standard)
*   **Core Technologies:**
    *   **SFML:** A simple and fast multimedia library for creating games and multimedia applications.
    *   **CMake:** A cross-platform build system generator.
*   **Dependencies:**
    *   **SFML 3.0.x:** Used for graphics, windowing, and input.
    *   **MyUI:** A UI library, included as a dependency but not yet integrated.
    *   Dependencies are managed via CMake's `FetchContent` from their respective GitHub repositories.

### Architecture

The project follows a classic game loop architecture with an object-oriented design:

*   **`Game`:** The main class that owns the game window and runs the main game loop.
*   **`Level`:** Manages the game world, including the player and other entities.
*   **`Entity`:** A base class for all dynamic game objects, defining a common interface for updates, event handling, and rendering.
*   **`Player`:** A subclass of `Entity` that represents the user-controlled character.
*   **`AssetManager`:** A singleton class responsible for loading and managing game assets like textures and fonts.
*   **`Map`:** A class intended to load and manage tile-based level data (currently a stub).

## Building and Running

The project uses CMake for building.

### Prerequisites

*   A C++ compiler supporting C++23.
*   CMake (version 3.16 or higher).
*   Git (for fetching dependencies).

### Build Steps

1.  **Configure CMake:**
    ```bash
    cmake -B build
    ```
    This command configures the project and downloads dependencies into the `build/_deps` directory.

2.  **Build the Project:**
    ```bash
    cmake --build build
    ```
    This compiles the source code and creates the executable. On Windows with Visual Studio, it may be necessary to specify the configuration (e.g., `cmake --build build --config Debug`).

### Running the Game

The compiled executable will be located in the `build/bin/` directory.

*   **Windows:** `build\bin\Debug\Platformer.exe`
*   **Linux/macOS:** `./build/bin/Platformer`

## Development Conventions

*   **Coding Style:** The codebase uses modern C++ features. Adhere to the existing style, including the use of `#pragma once` for header guards and the general class structure.
*   **File Structure:**
    *   Header files (`.hpp`) are placed in `Game/include/`.
    *   Source files (`.cpp`) are placed in `Game/src/`.
    *   The main entry point is `Game/main.cpp`.
*   **Assets:** Game assets (images, fonts, etc.) are located in the `assets/` directory. The `AssetManager` automatically searches for this directory starting from the executable's location.
