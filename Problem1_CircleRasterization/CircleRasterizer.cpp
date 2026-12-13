/**
 * @file CircleRasterizer.cpp
 * @brief Implementation of Problem 1 circle rasterization and inner/outer bound calculation.
 */
#include "CircleRasterizer.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace articulus {

RasterizationResult CircleRasterizer::rasterize(
    const Point2D& center,
    double radius,
    const GridModel& grid,
    double gridSpacing) {
    RasterizationResult result;
    result.center = center;
    result.originalRadius = radius;

    if (!GeometryUtils::isFinite(center.x) ||
        !GeometryUtils::isFinite(center.y) ||
        !GeometryUtils::isFinite(radius) ||
        !GeometryUtils::isFinite(gridSpacing) ||
        radius <= 1e-6 ||
        gridSpacing <= 1e-6) {
        return result;
    }

    result.valid = true;
    const double halfStep = 0.5 * gridSpacing;
    const double rSq = radius * radius;
    const auto& points = grid.getPoints();

    double minDist = std::numeric_limits<double>::max();
    double maxDist = 0.0;

    for (std::size_t i = 0; i < points.size(); ++i) {
        const double dx = points[i].x - center.x;
        const double dy = points[i].y - center.y;
        const double adx = std::abs(dx);
        const double ady = std::abs(dy);

        bool select = false;

        // Steep arc: sample nearest grid column along horizontal row y = points[i].y
        if (adx >= ady && ady <= radius) {
            const double targetX = std::sqrt(std::max(0.0, rSq - dy * dy));
            if (std::abs(adx - targetX) <= halfStep) {
                select = true;
            }
        }

        // Shallow arc: sample nearest grid row along vertical column x = points[i].x
        if (!select && ady >= adx && adx <= radius) {
            const double targetY = std::sqrt(std::max(0.0, rSq - dx * dx));
            if (std::abs(ady - targetY) <= halfStep) {
                select = true;
            }
        }

        if (select) {
            result.selectedIndices.push_back(static_cast<int>(i));
            const double dist = std::hypot(dx, dy);
            minDist = std::min(minDist, dist);
            maxDist = std::max(maxDist, dist);
        }
    }

    if (!result.selectedIndices.empty()) {
        result.hasBounds = true;
        result.innerRadius = minDist;
        result.outerRadius = maxDist;
    }

    return result;
}

} // namespace articulus
