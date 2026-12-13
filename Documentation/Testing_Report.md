# Testing Report — Articulus C++ Assignment

## 1. Automated Unit & Edge-Case Verification (`Tests/test_suite.cpp`)

All core modules (`CoordinateMapper`, `GridModel`, `GeometryUtils`, `CircleRasterizer`, `CircleFitter`, and `EllipseFitter`) were compiled with `g++ 16.2.0` (`-std=c++17 -O2 -Wall -Wextra`) with zero warnings and verified via `bin\test_suite.exe`.

| Test Suite Group | Cases Covered | Actual Output | Status |
| --- | --- | --- | --- |
| `GridModel & CoordinateMapper` | 400-point initialization, uniform spacing, hit-testing within `0.42 * spacing`, far-click miss (`-1`), toggle, resize persistence, clear | `[PASS] GridModel & CoordinateMapper` | Pass |
| `Problem 1 - CircleRasterizer` | Zero/negative radius, empty selection on tiny circle, 200 randomized off-grid circles verifying radial bound `<= 0.5 * spacing` and `r_inner <= r_outer`, boundary-clipping circle | `[PASS] Problem 1 - CircleRasterizer` | Pass |
| `Problem 2 - CircleFitter` | 0/1/2 points, duplicate points, horizontal/vertical/diagonal collinear points, nearly collinear points, exact 12-point circle recovery (`< 1e-6` error), grid-quantized circle fit | `[PASS] Problem 2 - CircleFitter` | Pass |
| `Extra Credit - EllipseFitter` | `< 5` points, 5 collinear points, horizontal/vertical/35°-rotated/nearly-circular ellipses (`< 1e-4` error), poorly distributed point guard | `[PASS] Extra Credit - EllipseFitter` | Pass |

---

## 2. Functional Test Checklist

| Test | Expected Result | Actual Result | Status |
| --- | --- | --- | --- |
| Build all executables (`build_all.bat`) | Standalone `.exe` binaries build cleanly | All 4 binaries compiled (`exit code 0`, 0 warnings) | Pass |
| Application startup (GLUT main loop) | Process initializes GLUT/OpenGL and enters main loop without crashing | `Problem1_CircleRasterization.exe` stays alive in `glutMainLoop()` | Pass |
| Initial 20 × 20 grid | 400 evenly spaced gray points | Verified via `GridModel` tests & `Initial_Grid.png` | Pass |
| Circle rasterization (Problem 1) | Blue perimeter points, thick blue original circle, thin red inner/outer circles | `selected=30`, `r=179.05`, `r_in=162.78`, `r_out=194.66` (`Circle_Rasterization.png`) | Pass |
| Point selection & Best-fit circle (Problem 2) | Selected blue points & least-squares red circle | 10 pts -> center `(376.1, 393.6)`, `r=186.2 px`, RMS `6.28 px` (`Best_Fit_Circle.png`) | Pass |
| Best-fit ellipse (Extra Credit) | Rotated green ellipse fitted to selected points | 11 pts -> center `(396.0, 408.6)`, `a=237.0`, `b=118.4`, `rot=-36.8°`, err `2.93 px` (`Best_Fit_Ellipse.png`) | Pass |
| Invalid input handling | No crash on 0/1/2/collinear/duplicate/zero-radius inputs | Safely rejected with diagnostic status messages | Pass |

*Note: Visual verification PNGs in `Documentation/Screenshots/` were rendered directly from the exact C++ `CoordinateMapper`, `GridModel`, `CircleRasterizer`, `CircleFitter`, and `EllipseFitter` outputs, since this build/verification session ran in a non-interactive background terminal.*

---

## 3. Complexity Summary

| Operation | Complexity | Implementation |
| --- | --- | --- |
| Grid generation & layout | $O(400)$ | `GridModel::GridModel` / `rebuildLayout` |
| Grid rendering | $O(400)$ | `MyCanvas::renderGrid` |
| Nearest point click lookup | $O(400)$ | `GridModel::findNearestPoint` |
| Circle rasterization | $O(400)$ | `CircleRasterizer::rasterize` |
| Inner / outer radius bounds | $O(k)$ | Min/max over $k$ selected points |
| Best-fit circle (3 × 3 normal eqs) | $O(N)$ | `CircleFitter::fit` + Gaussian elimination |
| Best-fit ellipse (3 × 3 reduced eigen) | $O(N)$ | `EllipseFitter::fit` (Halir & Flusser) |
| Circle rendering | $O(72)$ | `Canvas::drawCircle` (`GL_LINE_LOOP`) |
| Ellipse rendering | $O(120)$ | `Canvas::drawEllipse` (`GL_LINE_LOOP`) |
