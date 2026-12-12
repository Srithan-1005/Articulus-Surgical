# Articulus C++ Software Engineer Assignment

## Overview
This solution implements both mandatory problems for the Articulus C++ Software Engineer Assessment using the supplied OpenGL/GLUT `Canvas` framework, Visual Studio 2013 (`v120`, Win32) compatibility, and zero third-party mathematical or graphics libraries.

- **Problem 1 (`Problem1_CircleRasterization`)**: Interactive circle drawing on a 20×20 grid with adaptive angular-sector nearest-neighbor rasterization and concentric inner/outer bounding circles.
- **Problem 2 (`Problem2_BestFitCircle`)**: Interactive point selection on a 20×20 grid with algebraic least-squares circle fitting solved via mean-centered normal equations and Gaussian elimination with partial pivoting.

## Technology Stack
- **Language**: C++ (Visual Studio 2013 / `v120` compatible)
- **Graphics & Windowing**: OpenGL + GLUT (`glut.h`, `glut32.lib`, `glut32.dll`)
- **Platform**: Win32 (x86)

## Folder Structure
```text
ArticulusCppAssignment/
├── Assignment.sln
├── README.md
├── Common/
│   ├── GridPoint.h
│   ├── GridModel.h / GridModel.cpp
│   ├── GeometryUtils.h / GeometryUtils.cpp
│   └── CoordinateMapper.h / CoordinateMapper.cpp
├── Framework/
│   ├── Canvas.h / Canvas.cpp
│   ├── glut.h
│   ├── glut32.lib
│   └── glut32.dll
├── Problem1_CircleRasterization/
│   ├── Problem1_CircleRasterization.vcxproj
│   ├── main.cpp
│   ├── Problem1Canvas.h / Problem1Canvas.cpp
│   └── CircleRasterizer.h / CircleRasterizer.cpp
├── Problem2_BestFitCircle/
│   ├── Problem2_BestFitCircle.vcxproj
│   ├── main.cpp
│   ├── Problem2Canvas.h / Problem2Canvas.cpp
│   └── CircleFitter.h / CircleFitter.cpp
└── Documentation/
    ├── Algorithm_Explanation.md
    ├── Testing_Report.md
    └── Screenshots/
```

## Build & Run Instructions (Windows / Visual Studio)
1. Open `ArticulusCppAssignment/Assignment.sln` in Visual Studio 2013 (or newer with v120/retarged toolset).
2. Select **Debug | Win32** or **Release | Win32**.
3. Build the solution (`Ctrl+Shift+B`). The post-build step automatically copies `Framework/glut32.dll` into the output directory.
4. Set either `Problem1_CircleRasterization` or `Problem2_BestFitCircle` as the Startup Project and run (`F5` or `Ctrl+F5`).

## Controls

### Problem 1: Circle Rasterization
- **Left Mouse Button (Press + Drag + Release)**: Define circle center at press, preview radius while dragging, and rasterize on release.
- **C / c**: Clear the current circle and reset all 400 grid points to gray.
- **ESC**: Exit.

### Problem 2: Best-Fit Circle
- **Left Mouse Button (Click)**: Toggle the nearest grid point between unselected (gray) and selected (blue).
- **G / g**: Compute and display the least-squares best-fit circle.
- **C / c**: Clear all selections and the fitted circle.
- **ESC**: Exit.
