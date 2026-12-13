/**
 * @file EllipseFitter.h
 * @brief Extra Credit solver: Numerically stable Direct Least-Squares Best-Fit Ellipse
 *        (Fitzgibbon / Halir-Flusser constrained conic fit).
 */
#ifndef ARTICULUS_EXTRA_ELLIPSE_FITTER_H
#define ARTICULUS_EXTRA_ELLIPSE_FITTER_H

#include "../Common/GeometryUtils.h"

#include <string>
#include <vector>

namespace articulus {

/**
 * @brief Result returned by EllipseFitter::fit.
 */
struct EllipseFitResult {
    bool valid;
    Point2D center;
    double semiMajor;
    double semiMinor;
    double angleRadians;
    double rmsSampsonError;
    std::string message;

    EllipseFitResult()
        : valid(false),
          center(0.0, 0.0),
          semiMajor(0.0),
          semiMinor(0.0),
          angleRadians(0.0),
          rmsSampsonError(0.0),
          message("") {}
};

/**
 * @brief Fits a general 2D rotated ellipse A*x^2 + B*x*y + C*y^2 + D*x + E*y + F = 0
 *        subject to 4*A*C - B^2 > 0 using Halir & Flusser's reduced 3x3 eigensystem.
 */
class EllipseFitter {
public:
    static constexpr double kMaxReasonableAxis = 1e5;

    /**
     * @brief Fits an ellipse to >= 5 non-collinear 2D points.
     */
    static EllipseFitResult fit(const std::vector<Point2D>& points);
};

} // namespace articulus

#endif // ARTICULUS_EXTRA_ELLIPSE_FITTER_H
