# Articulus — Software Engineer (C++) Assignment

Interactive OpenGL/GLUT C++ geometry applications solving **Problem 1 (Circle Rasterization)**, **Problem 2 (Least-Squares Best-Fit Circle)**, and **Extra Credit (Direct Least-Squares Best-Fit Ellipse)** on a shared 20 × 20 discrete point grid.

---

## Development Environment & Dependencies

- **Language Standard:** C++17 (`<cmath>`, `<vector>`, `<array>`, `<algorithm>`)
- **Graphics Framework:** OpenGL (`opengl32`, `glu32`) + FreeGLUT 3.8.0 (bundled under `Dependencies/freeglut/` with relative paths; no third-party math/linear-algebra libraries)
- **Tested Toolchain:** MinGW-w64 GCC 16.2.0 (`BrechtSanders.WinLibs.POSIX.UCRT`) + CMake 4.4.4 / Ninja
- **Visual Studio Support:** Independent `.sln`, `.vcxproj`, and `.vcxproj.filters` project files are provided for Visual Studio 2019/2022 (`v142` toolset, `Win32` and `x64`, relative paths only).

---

## Project Architecture

```text
articulus/
├── README.md
├── build_all.bat                        # Builds all 3 apps + unit test suite (g++)
├── Dependencies/freeglut/               # Bundled FreeGLUT 3.8.0 headers & libraries
├── Common/
│   ├── glut.h                           # Cross-toolchain GLUT/FreeGLUT header wrapper
│   ├── Canvas.h / Canvas.cpp            # Base OpenGL/GLUT wrapper + glutMotionFunc extension
│   ├── CoordinateMapper.h / .cpp        # Logical (row, col) <-> Canvas pixel mapping
│   ├── GeometryUtils.h / .cpp           # Distance, deduplication, collinearity, Gaussian elimination
│   └── GridModel.h / .cpp               # 20 x 20 (400-point) grid state and hit-testing
├── Problem1_CircleRasterization/
│   ├── Project.sln / .vcxproj / .filters
│   ├── main.cpp
│   ├── MyCanvas.h / MyCanvas.cpp
│   └── CircleRasterizer.h / .cpp
├── Problem2_BestFitCircle/
│   ├── Project.sln / .vcxproj / .filters
│   ├── main.cpp
│   ├── MyCanvas.h / MyCanvas.cpp
│   └── CircleFitter.h / .cpp
├── Extra_Credit/
│   ├── Project.sln / .vcxproj / .filters
│   ├── main.cpp
│   ├── MyCanvas.h / MyCanvas.cpp
│   └── EllipseFitter.h / .cpp
├── Tests/
│   └── test_suite.cpp                   # Automated unit and edge-case tests
└── Documentation/
    ├── Algorithm_Explanation.md
    ├── Testing_Report.md
    └── Screenshots/
```

---

## Build & Run Instructions

### Option A: MinGW-w64 / `build_all.bat` (Ready to Run)

From the repository root:

```bat
build_all.bat
```

This compiles standalone executables into `bin\` and runs the test suite:
- `bin\Problem1_CircleRasterization.exe`
- `bin\Problem2_BestFitCircle.exe`
- `bin\Extra_Credit.exe`
- `bin\test_suite.exe`

### Option B: Visual Studio 2019 / 2022

1. Open any of the independent solution files:
   - `Problem1_CircleRasterization\Project.sln`
   - `Problem2_BestFitCircle\Project.sln`
   - `Extra_Credit\Project.sln`
2. Select `Release` or `Debug` (`x64` or `Win32`), ensuring matching `freeglut.lib` architecture in `Dependencies\freeglut\lib\` (or update `Additional Library Directories` if using an MSVC-compiled `freeglut.lib`).
3. Build and run (`Ctrl+F5`).

---

## Controls

### Problem 1 — Circle Rasterization
| Control | Action |
| --- | --- |
| **Left Mouse Press & Drag** | Sets exact (unsnapped) center at mouse-down and dynamically previews radius |
| **Left Mouse Release** | Rasterizes circumference onto 20 × 20 grid (blue points), draws thick blue original circle and thin red inner/outer bounding circles |
| **New Drag** | Automatically resets previous circle and grid state |
| **`C` / `R`** | Clear current circle and reset all 400 grid points to gray |
| **`ESC`** | Exit application |

### Problem 2 — Best-Fit Circle
| Control | Action |
| --- | --- |
| **Left Mouse Click** | Toggle nearest grid point between gray (unselected) and blue (selected) |
| **`G`** | Compute and render Algebraic Least-Squares Best-Fit Circle (red) |
| **`C`** | Clear all selected points and remove fitted circle |
| **`ESC`** | Exit application |

### Extra Credit — Best-Fit Ellipse
| Control | Action |
| --- | --- |
| **Left Mouse Click** | Toggle nearest grid point between gray and blue |
| **`G`** | Compute and render Direct Least-Squares Best-Fit Ellipse (green, requires ≥ 5 non-collinear points) |
| **`C`** | Clear all selected points and remove fitted ellipse |
| **`ESC`** | Exit application |

---

## Implemented Algorithms (Summary)

- **Shared Canvas & Mouse Motion Extension:** Extended `Canvas` with `glutMotionFunc(mouseMotionCallback)` forwarding to `virtual void onMouseMotion(int x, int y)` so continuous dragging updates the circle radius smoothly.
- **Problem 1 (`CircleRasterizer`):** Generalized dominant-axis scanline midpoint criterion in $O(400)$ time, selecting an 8-connected perimeter without interior fill or gaps; inner/outer radii computed as $\min d_i$ and $\max d_i$ across selected points.
- **Problem 2 (`CircleFitter`):** Centroid-shifted Algebraic Least-Squares 3 × 3 normal equations solved via Gaussian elimination with partial pivoting, rejecting $< 3$ distinct points, collinear/nearly collinear inputs, and non-positive or unbounded radii.
- **Extra Credit (`EllipseFitter`):** Halir & Flusser's numerically stable 3 × 3 reduced eigensystem enforcing $4AC - B^2 > 0$, supporting horizontal, vertical, rotated, and nearly circular ellipses.

See [Documentation/Algorithm_Explanation.md](Documentation/Algorithm_Explanation.md) and [Documentation/Testing_Report.md](Documentation/Testing_Report.md) for full details.

---

## Known Limitations

- The bundled `Dependencies\freeglut\lib\` contains MinGW-w64 (`x64`) static/import libraries built from FreeGLUT 3.8.0 source; if building directly inside Visual Studio with MSVC, link an MSVC-built `freeglut.lib` (or generate an import `.lib` from `Dependencies\freeglut\bin\libfreeglut.dll` via `lib /def`).
- Problem 2 uses algebraic least-squares fitting rather than iterative nonlinear geometric (Levenberg-Marquardt) fitting; for points distributed on a very short arc with high discretization noise, algebraic distance slightly favors smaller radii.
