/**
 * @file CircleRasterizer.h
 * @brief Problem 1 solver: selects 20x20 grid points representing a circle and computes inner/outer bounds.
 */
#ifndef ARTICULUS_PROBLEM1_CIRCLE_RASTERIZER_H
#define ARTICULUS_PROBLEM1_CIRCLE_RASTERIZER_H

#include "../Common/GeometryUtils.h"
#include "../Common/GridModel.h"

#include <vector>

namespace articulus {

/**
 * @brief Holds the output of Problem 1 circle rasterization.
 */
struct RasterizationResult {
    bool valid;
    bool hasBounds;
    Point2D center;
    double originalRadius;
    double innerRadius;
    double outerRadius;
    std::vector<int> selectedIndices;

    RasterizationResult()
        : valid(false),
          hasBounds(false),
          center(0.0, 0.0),
          originalRadius(0.0),
          innerRadius(0.0),
          outerRadius(0.0) {}
};

/**
 * @brief Identifies discrete grid points best representing an arbitrary continuous circle
 *        and calculates inner and outer bounding circle radii.
 */
class CircleRasterizer {
public:
    /**
     * @brief Rasterizes a circle onto the 20 x 20 grid in O(400) time.
     *
     * Strategy (Generalized Dominant-Axis Midpoint Criterion):
     *   For each grid point (x_i, y_i) with offset (dx, dy) from the exact circle center:
     *   - In steep octants (|dx| >= |dy|), if the circle crosses horizontal line y = y_i
     *     (|dy| <= r), select the point if its horizontal distance to the exact circumference
     *     intersection sqrt(r^2 - dy^2) is within half the grid spacing (<= 0.5 * spacing).
     *   - In shallow octants (|dy| >= |dx|), if the circle crosses vertical line x = x_i
     *     (|dx| <= r), select the point if its vertical distance to sqrt(r^2 - dx^2)
     *     is within half the grid spacing (<= 0.5 * spacing).
     *
     *   This yields an 8-connected single-point-thick perimeter with no interior fill
     *   and no gaps, even for arbitrary off-grid centers and floating-point radii.
     *
     * Inner & Outer Circle Radii:
     *   - innerRadius = min distance from original center among selected grid points.
     *   - outerRadius = max distance from original center among selected grid points.
     */
    static RasterizationResult rasterize(
        const Point2D& center,
        double radius,
        const GridModel& grid,
        double gridSpacing);
};

} // namespace articulus

#endif // ARTICULUS_PROBLEM1_CIRCLE_RASTERIZER_H
