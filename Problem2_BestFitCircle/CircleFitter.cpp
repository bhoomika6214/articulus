/**
 * @file CircleFitter.cpp
 * @brief Implementation of Algebraic Least-Squares circle fitting.
 */
#include "CircleFitter.h"

#include <cmath>
#include <cstdio>

namespace articulus {

CircleFitResult CircleFitter::fit(const std::vector<Point2D>& points) {
    CircleFitResult result;

    if (points.empty()) {
        result.message = "No points selected. Click grid points, then press G.";
        return result;
    }

    if (points.size() < 3) {
        result.message = "Insufficient points: select at least 3 non-collinear points.";
        return result;
    }

    // Remove duplicate/near-identical points so repeated coordinates do not fool the count.
    const std::vector<Point2D> uniquePts = GeometryUtils::deduplicatePoints(points, 1e-6);
    if (uniquePts.size() < 3) {
        result.message = "Insufficient distinct points: select at least 3 unique points.";
        return result;
    }

    if (GeometryUtils::arePointsCollinear(uniquePts, 1e-6)) {
        result.message = "Collinear or nearly collinear points: cannot fit a unique circle.";
        return result;
    }

    // Shift to centroid (meanX, meanY) for dramatically improved numerical conditioning.
    const Point2D mean = GeometryUtils::computeCentroid(uniquePts);
    const std::size_t n = uniquePts.size();

    double suu = 0.0;
    double suv = 0.0;
    double svv = 0.0;
    double su = 0.0;
    double sv = 0.0;
    double suz = 0.0;
    double svz = 0.0;
    double sz = 0.0;

    for (const Point2D& p : uniquePts) {
        const double u = p.x - mean.x;
        const double v = p.y - mean.y;
        const double z = u * u + v * v;

        suu += u * u;
        suv += u * v;
        svv += v * v;
        su += u;
        sv += v;
        suz += u * z;
        svz += v * z;
        sz += z;
    }

    // Normal equations for u^2 + v^2 + A*u + B*v + C = 0:
    //   [ suu  suv  su ] [ A ]   [ -suz ]
    //   [ suv  svv  sv ] [ B ] = [ -svz ]
    //   [ su   sv   N  ] [ C ]   [ -sz  ]
    std::vector<std::vector<double>> A_mat = {
        {suu, suv, su},
        {suv, svv, sv},
        {su,  sv,  static_cast<double>(n)}
    };
    std::vector<double> rhs = {-suz, -svz, -sz};
    std::vector<double> sol;

    if (!GeometryUtils::solveLinearSystem(A_mat, rhs, sol, 1e-10)) {
        result.message = "Singular linear system (points are numerically degenerate).";
        return result;
    }

    const double A = sol[0];
    const double B = sol[1];
    const double C = sol[2];

    const double cx = mean.x - 0.5 * A;
    const double cy = mean.y - 0.5 * B;
    const double rSq = 0.25 * (A * A + B * B) - C;

    if (!GeometryUtils::isFinite(cx) ||
        !GeometryUtils::isFinite(cy) ||
        !GeometryUtils::isFinite(rSq) ||
        rSq <= 1e-9) {
        result.message = "Invalid fit: computed squared radius is non-positive or non-finite.";
        return result;
    }

    const double radius = std::sqrt(rSq);
    if (!GeometryUtils::isFinite(radius) || radius > kMaxReasonableRadius) {
        result.message = "Unstable fit: points are nearly collinear (radius exceeds bounds).";
        return result;
    }

    // Compute RMS radial residual over all input points.
    double sumSqErr = 0.0;
    const Point2D fittedCenter(cx, cy);
    for (const Point2D& p : uniquePts) {
        const double err = GeometryUtils::distance(p, fittedCenter) - radius;
        sumSqErr += err * err;
    }

    result.valid = true;
    result.center = fittedCenter;
    result.radius = radius;
    result.rmsError = std::sqrt(sumSqErr / static_cast<double>(uniquePts.size()));

    char buf[160];
    std::snprintf(
        buf,
        sizeof(buf),
        "Best-Fit Circle (%zu pts): center (%.1f, %.1f), r = %.1f px, RMS err = %.2f px",
        uniquePts.size(),
        result.center.x,
        result.center.y,
        result.radius,
        result.rmsError);
    result.message = buf;

    return result;
}

} // namespace articulus
