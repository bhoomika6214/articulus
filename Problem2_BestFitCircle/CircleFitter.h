/**
 * @file CircleFitter.h
 * @brief Problem 2 solver: Algebraic Least-Squares Best-Fit Circle using Gaussian elimination.
 */
#ifndef ARTICULUS_PROBLEM2_CIRCLE_FITTER_H
#define ARTICULUS_PROBLEM2_CIRCLE_FITTER_H

#include "../Common/GeometryUtils.h"

#include <string>
#include <vector>

namespace articulus {

/**
 * @brief Result returned by CircleFitter::fit.
 */
struct CircleFitResult {
    bool valid;
    Point2D center;
    double radius;
    double rmsError;
    std::string message;

    CircleFitResult()
        : valid(false),
          center(0.0, 0.0),
          radius(0.0),
          rmsError(0.0),
          message("") {}
};

/**
 * @brief Fits a 2D circle to N points using centroid-shifted Algebraic Least Squares
 *        and a 3x3 normal equation system solved via Gaussian elimination with partial pivoting.
 */
class CircleFitter {
public:
    static constexpr double kMaxReasonableRadius = 1e5;

    /**
     * @brief Fits a circle (x - a)^2 + (y - b)^2 = r^2 to the input points.
     *
     * Validates:
     *   - At least 3 distinct points.
     *   - Non-collinearity and non-singular 3x3 normal matrix.
     *   - Positive finite squared radius (r^2 > 0) and numerically bounded radius.
     */
    static CircleFitResult fit(const std::vector<Point2D>& points);
};

} // namespace articulus

#endif // ARTICULUS_PROBLEM2_CIRCLE_FITTER_H
