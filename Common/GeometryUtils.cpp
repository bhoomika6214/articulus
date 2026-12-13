/**
 * @file GeometryUtils.cpp
 * @brief Implementation of 2D geometry helpers and Gaussian elimination solver.
 */
#include "GeometryUtils.h"

#include <algorithm>
#include <cmath>

namespace articulus {

double GeometryUtils::distance(const Point2D& a, const Point2D& b) {
    return std::hypot(b.x - a.x, b.y - a.y);
}

double GeometryUtils::distanceSquared(const Point2D& a, const Point2D& b) {
    const double dx = b.x - a.x;
    const double dy = b.y - a.y;
    return dx * dx + dy * dy;
}

bool GeometryUtils::isFinite(double value) {
    return std::isfinite(value);
}

Point2D GeometryUtils::computeCentroid(const std::vector<Point2D>& points) {
    if (points.empty()) {
        return Point2D(0.0, 0.0);
    }
    double sumX = 0.0;
    double sumY = 0.0;
    for (const Point2D& p : points) {
        sumX += p.x;
        sumY += p.y;
    }
    const double invN = 1.0 / static_cast<double>(points.size());
    return Point2D(sumX * invN, sumY * invN);
}

std::vector<Point2D> GeometryUtils::deduplicatePoints(
    const std::vector<Point2D>& points,
    double tolerance) {
    const double tolSq = tolerance * tolerance;
    std::vector<Point2D> unique;
    unique.reserve(points.size());
    for (const Point2D& p : points) {
        if (!isFinite(p.x) || !isFinite(p.y)) {
            continue;
        }
        bool duplicate = false;
        for (const Point2D& existing : unique) {
            if (distanceSquared(p, existing) <= tolSq) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            unique.push_back(p);
        }
    }
    return unique;
}

bool GeometryUtils::arePointsCollinear(
    const std::vector<Point2D>& points,
    double ratioThreshold) {
    if (points.size() < 3) {
        return true;
    }
    const Point2D c = computeCentroid(points);
    double sxx = 0.0;
    double syy = 0.0;
    double sxy = 0.0;
    for (const Point2D& p : points) {
        const double ux = p.x - c.x;
        const double uy = p.y - c.y;
        sxx += ux * ux;
        syy += uy * uy;
        sxy += ux * uy;
    }

    const double trace = sxx + syy;
    if (trace <= kEpsilon) {
        return true;
    }

    // Eigenvalues of 2x2 symmetric covariance matrix:
    // lambda = 0.5 * (trace +/- sqrt((sxx - syy)^2 + 4 * sxy^2))
    const double diff = sxx - syy;
    const double disc = std::sqrt(diff * diff + 4.0 * sxy * sxy);
    const double lambdaMax = 0.5 * (trace + disc);
    const double lambdaMin = 0.5 * (trace - disc);

    if (lambdaMax <= kEpsilon) {
        return true;
    }
    return (lambdaMin / lambdaMax) <= ratioThreshold;
}

bool GeometryUtils::solveLinearSystem(
    std::vector<std::vector<double>>& A,
    std::vector<double>& b,
    std::vector<double>& x,
    double pivotTolerance) {
    const std::size_t n = A.size();
    if (n == 0 || b.size() != n) {
        return false;
    }
    for (const auto& row : A) {
        if (row.size() != n) {
            return false;
        }
    }

    // Compute infinity norm for relative singularity scaling.
    double maxEntry = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            maxEntry = std::max(maxEntry, std::abs(A[i][j]));
        }
    }
    if (maxEntry <= kEpsilon) {
        return false;
    }
    const double absTol = pivotTolerance * maxEntry;

    // Forward elimination with partial pivoting.
    for (std::size_t col = 0; col < n; ++col) {
        std::size_t pivotRow = col;
        double maxVal = std::abs(A[col][col]);
        for (std::size_t row = col + 1; row < n; ++row) {
            const double val = std::abs(A[row][col]);
            if (val > maxVal) {
                maxVal = val;
                pivotRow = row;
            }
        }

        if (maxVal <= absTol || !isFinite(maxVal)) {
            return false;
        }

        if (pivotRow != col) {
            std::swap(A[col], A[pivotRow]);
            std::swap(b[col], b[pivotRow]);
        }

        const double pivot = A[col][col];
        for (std::size_t row = col + 1; row < n; ++row) {
            const double factor = A[row][col] / pivot;
            if (factor == 0.0) {
                continue;
            }
            A[row][col] = 0.0;
            for (std::size_t k = col + 1; k < n; ++k) {
                A[row][k] -= factor * A[col][k];
            }
            b[row] -= factor * b[col];
        }
    }

    // Back substitution.
    x.assign(n, 0.0);
    for (std::size_t idx = n; idx-- > 0;) {
        double sum = b[idx];
        for (std::size_t k = idx + 1; k < n; ++k) {
            sum -= A[idx][k] * x[k];
        }
        const double diag = A[idx][idx];
        if (std::abs(diag) <= absTol) {
            return false;
        }
        x[idx] = sum / diag;
        if (!isFinite(x[idx])) {
            return false;
        }
    }
    return true;
}

} // namespace articulus
