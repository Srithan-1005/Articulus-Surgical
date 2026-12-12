# Algorithm Explanation

## 1. Shared 20×20 Grid & Coordinate Mapping
- **Grid**: `GRID_ROWS = 20`, `GRID_COLUMNS = 20`, `TOTAL_POINTS = 400`.
- **Coordinate System**: Incoming GLUT mouse coordinates use a top-left origin (`X` right, `Y` down). `Canvas::drawPoint` and `Canvas::drawCircle` convert `Y` internally via `cy = _height - cy` for OpenGL's bottom-left `gluOrtho2D` projection.
- **Resizing**: `CoordinateMapper::updateCanvasSize` computes uniform spacing `s = min(availWidth / 19, availHeight / 19)` and centers the 20×20 grid below a 52 px status area, preserving aspect ratio and preventing text overlap.

## 2. Problem 1: Circle Rasterization
1. **Radius Calculation**: On mouse-down at `(cx, cy)`, dragging to `(x, y)` updates `R = sqrt((x - cx)^2 + (y - cy)^2)`.
2. **Adaptive Angular Sectors**:
   - Circumference `C = 2 * pi * R`.
   - Sector count `K = clamp(round(C / (0.85 * s)), 8, 128)`, where `s` is the grid spacing.
3. **Radial Error & Tolerance**:
   - For each grid point `(px, py)`, distance `d = sqrt((px - cx)^2 + (py - cy)^2)` and radial error `e = |d - R|`.
   - Radial tolerance `tol = (sqrt(2) / 2) * s` (half the diagonal of a grid cell).
   - Within each angular sector, the point with minimum `e <= tol` is selected, then deduplicated.
4. **Inner & Outer Circles**:
   - Concentric with `(cx, cy)`: `innerRadius = min(d)` and `outerRadius = max(d)` over the selected representative points.
5. **Time Complexity**: `O(N)` where `N = 400` grid points.

## 3. Problem 2: Algebraic Least-Squares Circle Fitting
1. **Equation**: `(x - a)^2 + (y - b)^2 = r^2` expands to `x^2 + y^2 + Ax + By + C = 0`.
2. **Mean-Centering**: Coordinates are shifted by `(meanX, meanY)` (`u = x - meanX`, `v = y - meanY`) before forming the normal equations to improve numerical conditioning.
3. **Normal Equations**:
   - `sum(u^2) A + sum(uv) B + sum(u) C = -sum(u(u^2 + v^2))`
   - `sum(uv) A + sum(v^2) B + sum(v) C = -sum(v(u^2 + v^2))`
   - `sum(u) A + sum(v) B + n C = -sum(u^2 + v^2)`
4. **Gaussian Elimination with Partial Pivoting**:
   - Solves the 3×3 system in `O(1)` time, swapping rows for the largest pivot in each column and rejecting near-zero pivots (`<= 1e-10 * maxEntry`) caused by collinear, repeated, or ill-conditioned points.
5. **Parameter Recovery**:
   - `centerX = meanX - A / 2`, `centerY = meanY - B / 2`, `radius = sqrt((A^2 + B^2) / 4 - C)`.
   - Validates `radiusSq > EPSILON` and finiteness of all outputs.
6. **Time Complexity**: `O(M)` where `M` is the number of selected points (`M <= 400`).
