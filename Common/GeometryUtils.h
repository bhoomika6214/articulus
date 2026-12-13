/**
 * @file GeometryUtils.h
 * @brief Reusable 2D geometry primitives, vector helpers, and linear system solver.
 */
#ifndef ARTICULUS_COMMON_GEOMETRY_UTILS_H
#define ARTICULUS_COMMON_GEOMETRY_UTILS_H

#include <vector>

namespace articulus {

/**
 * @brief Represents a 2D point in floating-point canvas coordinates.
 */
struct Point2D {
    double x;
    double y;

    Point2D() : x(0.0), y(0.0) {}
    Point2D(double px, double py) : x(px), y(py) {}
};

/**
 * @brief Collection of pure geometric and numerical utility functions.
 */
class GeometryUtils {
public:
    static constexpr double kEpsilon = 1e-9;

    /**
     * @brief Computes Euclidean distance between two 2D points.
     */
    static double distance(const Point2D& a, const Point2D& b);

    /**
     * @brief Computes squared Euclidean distance between two 2D points.
     */
    static double distanceSquared(const Point2D& a, const Point2D& b);

    /**
     * @brief Checks if a floating-point value is finite (neither NaN nor Inf).
     */
    static bool isFinite(double value);

    /**
     * @brief Computes the centroid (mean position) of a non-empty point set.
     */
    static Point2D computeCentroid(const std::vector<Point2D>& points);

    /**
     * @brief Deduplicates points that are closer than tolerance.
     */
    static std::vector<Point2D> deduplicatePoints(
        const std::vector<Point2D>& points,
        double tolerance = 1e-6);

    /**
     * @brief Checks whether a point set is collinear (or nearly collinear).
     *
     * Computes the normalized ratio of the smaller variance eigenvalue
     * to the larger variance eigenvalue of the centered 2D point cloud.
     *
     * @param points Input points.
     * @param ratioThreshold Threshold below which points are considered collinear.
     * @return true if fewer than 2 distinct directions exist (collinear).
     */
    static bool arePointsCollinear(
        const std::vector<Point2D>& points,
        double ratioThreshold = 1e-6);

    /**
     * @brief Solves an N x N linear system A * x = b using Gaussian elimination
     *        with partial pivoting.
     *
     * @param A Square matrix (modified in place).
     * @param b Right-hand side vector (modified in place).
     * @param x Output solution vector of size N.
     * @param pivotTolerance Minimum acceptable absolute pivot relative to matrix norm.
     * @return true if solved successfully; false if singular or ill-conditioned.
     */
    static bool solveLinearSystem(
        std::vector<std::vector<double>>& A,
        std::vector<double>& b,
        std::vector<double>& x,
        double pivotTolerance = 1e-12);
};

} // namespace articulus

#endif // ARTICULUS_COMMON_GEOMETRY_UTILS_H
