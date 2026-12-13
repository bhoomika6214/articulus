# Algorithm Explanation — Articulus C++ Assignment

## 1. Shared Foundation (Grid, Coordinate Mapping, and Canvas Extension)

### 1.1 Window & Coordinate System
`Canvas` initializes GLUT with double-buffered RGB rendering (`GLUT_DOUBLE | GLUT_RGB`) and sets a top-left orthographic projection `gluOrtho2D(0, width, height, 0)` inside `onReshape()`. This aligns OpenGL drawing coordinates 1:1 with GLUT mouse event coordinates `(x, y)` without vertical inversion.

### 1.2 Mouse Motion Callback Extension
The starter framework only registered `glutMouseFunc` and `glutKeyboardFunc`. To support continuous circle preview dragging in Problem 1, `Canvas` adds:
- `virtual void onMouseMotion(int x, int y);`
- Static forwarding callback `Canvas::mouseMotionCallback(int x, int y)`
- Registration via `glutMotionFunc(mouseMotionCallback)` in `Canvas::init()`

### 1.3 20 × 20 Grid & Coordinate Mapping
`CoordinateMapper` keeps the 20 × 20 grid centered and square inside the canvas regardless of window aspect ratio:
$$\text{gridSpan} = \min(\text{width}, \text{height}) - 2 \cdot \text{margin}, \qquad h = \frac{\text{gridSpan}}{19}$$
$$\text{startX} = \frac{\text{width} - \text{gridSpan}}{2}, \qquad \text{startY} = \frac{\text{height} - \text{gridSpan}}{2}$$
Each point `(row, col)` maps to:
$$x = \text{startX} + \text{col} \cdot h, \qquad y = \text{startY} + \text{row} \cdot h$$
Equal horizontal and vertical spacing ensures Euclidean circles in pixel space remain circular in grid space.

`GridModel` stores all 400 `GridPoint` entries in a contiguous `std::vector<GridPoint>` and preserves selection flags across window resizes.

---

## 2. Problem 1 — Circle Rasterization

### 2.1 Interaction Flow
1. **Mouse Down:** Captures exact `(x, y)` coordinates as `dragCenter_` (not snapped to the nearest grid point), resets previous results and grid colors, and sets `isDragging_ = true`.
2. **Mouse Motion:** Continuously computes Euclidean radius $r = \sqrt{(x - c_x)^2 + (y - c_y)^2}$ in floating point and redraws the preview circle.
3. **Mouse Release:** Finalizes `radius`, runs `CircleRasterizer::rasterize()`, highlights selected grid points in blue, draws the original circle in thick blue (`glLineWidth(3.0f)`), and draws inner/outer bounding circles in thin red (`glLineWidth(1.25f)`), restoring `glLineWidth(1.0f)` afterward.

### 2.2 Discrete Grid Point Selection Strategy
Given arbitrary off-grid center $(c_x, c_y)$, floating-point radius $r$, and grid spacing $h$:
For each grid point $(x_i, y_i)$, let $\Delta x = x_i - c_x$ and $\Delta y = y_i - c_y$:
- **Steep octants ($|\Delta x| \ge |\Delta y|$):** If the circle intersects horizontal line $y = y_i$ ($|\Delta y| \le r$), the exact horizontal offset to the circumference is $x^* = \sqrt{r^2 - \Delta y^2}$. The point is selected if:
  $$||\Delta x| - x^*| \le 0.5 \, h$$
- **Shallow octants ($|\Delta y| \ge |\Delta x|$):** If the circle intersects vertical line $x = x_i$ ($|\Delta x| \le r$), the exact vertical offset is $y^* = \sqrt{r^2 - \Delta x^2}$. The point is selected if:
  $$||\Delta y| - y^*| \le 0.5 \, h$$

**Properties:**
- Runs in a single $O(400)$ pass with zero interior filling.
- Generalizes Bresenham/Midpoint 8-connected rasterization to arbitrary off-grid centers and non-integer radii.
- Guarantees every selected point lies within radial error $|d_i - r| \le 0.5 \, h$.

### 2.3 Inner and Outer Bounding Circles
Over the selected grid point set $S$:
$$d_i = \sqrt{(x_i - c_x)^2 + (y_i - c_y)^2}$$
$$r_{\text{inner}} = \min_{i \in S} d_i, \qquad r_{\text{outer}} = \max_{i \in S} d_i$$
Both circles are centered at the exact original mouse-down center $(c_x, c_y)$. If $S$ is empty (e.g., zero radius or tiny circle between grid points), bounds rendering is skipped safely without crashing.

---

## 3. Problem 2 — Best-Fit Circle

### 3.1 Point Selection
Clicking within `0.42 * spacing` of a grid point toggles its state between unselected (gray) and selected (blue). Clicks outside this threshold are ignored.

### 3.2 Centroid-Shifted Algebraic Least Squares
Expanding $(x - a)^2 + (y - b)^2 = r^2$ gives:
$$x^2 + y^2 + Ax + By + C = 0$$
To avoid ill-conditioning caused by large pixel coordinates, input points are shifted to their centroid $(\bar{x}, \bar{y})$:
$$u_i = x_i - \bar{x}, \qquad v_i = y_i - \bar{y}, \qquad z_i = u_i^2 + v_i^2$$
Minimizing $\sum_{i=1}^N (A u_i + B v_i + C + z_i)^2$ produces the 3 × 3 normal equation system:
$$\begin{bmatrix}
\sum u_i^2 & \sum u_i v_i & \sum u_i \\
\sum u_i v_i & \sum v_i^2 & \sum v_i \\
\sum u_i & \sum v_i & N
\end{bmatrix}
\begin{bmatrix} A \\ B \\ C \end{bmatrix}
=
\begin{bmatrix}
-\sum u_i z_i \\
-\sum v_i z_i \\
-\sum z_i
\end{bmatrix}$$

### 3.3 Gaussian Elimination & Parameter Recovery
`GeometryUtils::solveLinearSystem()` solves the 3 × 3 system via Gaussian elimination with partial pivoting and relative singularity checking. The circle parameters are recovered as:
$$a = \bar{x} - \frac{A}{2}, \qquad b = \bar{y} - \frac{B}{2}, \qquad r = \sqrt{\frac{A^2 + B^2}{4} - C}$$

### 3.4 Edge-Case & Degeneracy Validation
`CircleFitter::fit()` explicitly handles:
- **0, 1, or 2 points:** Rejected with clear diagnostic messages.
- **Repeated points:** Deduplicated via `GeometryUtils::deduplicatePoints()` before checking minimum point count.
- **Collinear / nearly collinear points:** Checked via the 2 × 2 covariance eigenvalue ratio $\lambda_{\min} / \lambda_{\max} \le 10^{-6}$ and singular pivot detection.
- **Non-positive $r^2$, NaN/Inf, or extreme unstable radii ($> 10^5$ px):** Rejected cleanly.

---

## 4. Extra Credit — Best-Fit Ellipse

### 4.1 Constrained Direct Least-Squares Formulation (Halir & Flusser)
A general 2D conic is:
$$A x^2 + B xy + C y^2 + D x + E y + F = 0$$
Points are centered at $(\bar{x}, \bar{y})$ and normalized by RMS spread $s$ so $(u_i, v_i) = ((x_i - \bar{x})/s, (y_i - \bar{y})/s)$. Partitioning the design matrix into quadratic terms $D_1 = [u^2, uv, v^2]$ and linear terms $D_2 = [u, v, 1]$ yields scatter blocks $S_1 = D_1^T D_1$, $S_2 = D_1^T D_2$, $S_3 = D_2^T D_2$.

Eliminating $[D, E, F]^T = -S_3^{-1} S_2^T [A, B, C]^T$ reduces Fitzgibbon's ellipse-constrained ($4AC - B^2 = 1$) generalized eigensystem to a 3 × 3 matrix:
$$M = C_1^{-1} (S_1 - S_2 S_3^{-1} S_2^T), \qquad C_1^{-1} = \begin{bmatrix} 0 & 0 & 0.5 \\ 0 & -1 & 0 \\ 0.5 & 0 & 0 \end{bmatrix}$$
Real eigenvalues of $M$ are computed analytically via depressed cubic roots (Cardano / Viète), nullvectors are extracted via row cross-products, and the eigenvector satisfying $4AC - B^2 > 0$ with minimum algebraic residual is selected.

### 4.2 Geometric Parameter Extraction & Rendering
From $(A, B, C, D, E, F)$:
$$u_c = \frac{2CD - BE}{B^2 - 4AC}, \qquad v_c = \frac{2AE - BD}{B^2 - 4AC}, \qquad \theta = \frac{1}{2} \operatorname{atan2}(B, A - C)$$
Principal curvatures $A', C'$ along $\theta$ yield $a_u = \sqrt{-F_c / A'}$ and $b_u = \sqrt{-F_c / C'}$, which are un-normalized by scale $s$ and rendered in `Canvas::drawEllipse()` via a 120-segment `GL_LINE_LOOP`.
