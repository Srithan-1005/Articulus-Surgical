# Testing Report

## Environment Note
Visual Studio / MSBuild (`cl.exe`) and a desktop GLUT runtime are not installed in the current automated environment. Therefore, compilation and interactive GUI execution have **not** been run here and must be verified on Windows with Visual Studio 2013+ (`Debug | Win32` and `Release | Win32`).

## Test Matrix

| Test Case | Expected Result | Actual Result | Status |
|---|---|---|---|
| Initial grid | 400 gray points centered in window | Pending Windows VS build/run | Not Run |
| Circle dragging (P1) | Thick blue preview circle updates smoothly | Pending Windows VS build/run | Not Run |
| Rasterization (P1) | Circumference grid points highlighted blue | Pending Windows VS build/run | Not Run |
| Inner/outer circles (P1) | Thin red concentric bounding circles | Pending Windows VS build/run | Not Run |
| Point selection (P2) | Click toggles gray/blue within threshold | Pending Windows VS build/run | Not Run |
| Best-fit circle (P2) | Green fitted circle displayed on `G` | Pending Windows VS build/run | Not Run |
| Clear command (P1/P2) | Grid resets to 400 gray points on `C` | Pending Windows VS build/run | Not Run |
| Invalid input (P2) | `< 3` or collinear points show error, no crash | Pending Windows VS build/run | Not Run |
