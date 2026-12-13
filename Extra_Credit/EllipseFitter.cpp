/**
 * @file EllipseFitter.cpp
 * @brief Implementation of numerically stable Direct Least-Squares ellipse fitting.
 */
#include "EllipseFitter.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <limits>

namespace articulus {

namespace {

constexpr double kPi = 3.14159265358979323846;

using Mat3 = std::array<std::array<double, 3>, 3>;
using Vec3 = std::array<double, 3>;

Vec3 cross3(const Vec3& a, const Vec3& b) {
    return {
        a[1] * b[2] - a[2] * b[1],
        a[2] * b[0] - a[0] * b[2],
        a[0] * b[1] - a[1] * b[0]
    };
}

double norm3(const Vec3& v) {
    return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

double dot3(const Vec3& a, const Vec3& b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

Vec3 matVec3(const Mat3& M, const Vec3& v) {
    return {
        M[0][0] * v[0] + M[0][1] * v[1] + M[0][2] * v[2],
        M[1][0] * v[0] + M[1][1] * v[1] + M[1][2] * v[2],
        M[2][0] * v[0] + M[2][1] * v[1] + M[2][2] * v[2]
    };
}

/**
 * @brief Computes all real eigenvalues of a 3x3 real matrix via depressed cubic roots.
 */
std::vector<double> realEigenvalues3x3(const Mat3& M) {
    const double c2 = M[0][0] + M[1][1] + M[2][2];
    const double c1 =
        (M[0][0] * M[1][1] - M[0][1] * M[1][0]) +
        (M[0][0] * M[2][2] - M[0][2] * M[2][0]) +
        (M[1][1] * M[2][2] - M[1][2] * M[2][1]);
    const double c0 =
        M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) -
        M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
        M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);

    // Depressed cubic: t^3 + p*t + q = 0 where lambda = t + c2/3
    const double p = c1 - (c2 * c2) / 3.0;
    const double q = -(2.0 * c2 * c2 * c2) / 27.0 + (c1 * c2) / 3.0 - c0;
    const double shift = c2 / 3.0;

    std::vector<double> roots;
    if (std::abs(p) < 1e-14 && std::abs(q) < 1e-14) {
        roots.push_back(shift);
        return roots;
    }

    const double halfQ = 0.5 * q;
    const double thirdP = p / 3.0;
    const double disc = halfQ * halfQ + thirdP * thirdP * thirdP;

    if (disc > 1e-14) {
        const double sqrtD = std::sqrt(disc);
        const double t = std::cbrt(-halfQ + sqrtD) + std::cbrt(-halfQ - sqrtD);
        roots.push_back(t + shift);
    } else if (p < -1e-14) {
        const double rho = 2.0 * std::sqrt(-thirdP);
        double arg = (3.0 * q) / (2.0 * p) * std::sqrt(-3.0 / p);
        arg = std::max(-1.0, std::min(1.0, arg));
        const double phi = std::acos(arg);
        for (int k = 0; k < 3; ++k) {
            const double t = rho * std::cos((phi - 2.0 * kPi * static_cast<double>(k)) / 3.0);
            roots.push_back(t + shift);
        }
    } else {
        roots.push_back(std::cbrt(-q) + shift);
    }
    return roots;
}

/**
 * @brief Extracts a unit nullspace vector of (M - lambda * I).
 */
bool nullVector3x3(const Mat3& M, double lambda, Vec3& outVec) {
    Mat3 N = M;
    N[0][0] -= lambda;
    N[1][1] -= lambda;
    N[2][2] -= lambda;

    const Vec3 r0 = N[0];
    const Vec3 r1 = N[1];
    const Vec3 r2 = N[2];

    const Vec3 c01 = cross3(r0, r1);
    const Vec3 c02 = cross3(r0, r2);
    const Vec3 c12 = cross3(r1, r2);

    Vec3 best = c01;
    double bestNorm = norm3(c01);
    if (norm3(c02) > bestNorm) {
        best = c02;
        bestNorm = norm3(c02);
    }
    if (norm3(c12) > bestNorm) {
        best = c12;
        bestNorm = norm3(c12);
    }

    if (bestNorm > 1e-12) {
        outVec = {best[0] / bestNorm, best[1] / bestNorm, best[2] / bestNorm};
        return true;
    }

    // Fallback for rank-1 matrix: pick vector orthogonal to the largest row.
    Vec3 maxRow = r0;
    if (norm3(r1) > norm3(maxRow)) maxRow = r1;
    if (norm3(r2) > norm3(maxRow)) maxRow = r2;
    const double rowNorm = norm3(maxRow);
    if (rowNorm <= 1e-12) {
        outVec = {1.0, 0.0, 0.0};
        return true;
    }
    const Vec3 basis = (std::abs(maxRow[0]) < 0.9 * rowNorm) ? Vec3{1.0, 0.0, 0.0} : Vec3{0.0, 1.0, 0.0};
    const Vec3 ortho = cross3(maxRow, basis);
    const double orthoNorm = norm3(ortho);
    if (orthoNorm <= 1e-12) {
        return false;
    }
    outVec = {ortho[0] / orthoNorm, ortho[1] / orthoNorm, ortho[2] / orthoNorm};
    return true;
}

} // namespace

EllipseFitResult EllipseFitter::fit(const std::vector<Point2D>& points) {
    EllipseFitResult result;

    if (points.empty()) {
        result.message = "No points selected. Select at least 5 points, then press G.";
        return result;
    }
    if (points.size() < 5) {
        result.message = "Insufficient points: select at least 5 non-collinear points.";
        return result;
    }

    const std::vector<Point2D> uniquePts = GeometryUtils::deduplicatePoints(points, 1e-6);
    if (uniquePts.size() < 5) {
        result.message = "Insufficient distinct points: select at least 5 unique points.";
        return result;
    }

    if (GeometryUtils::arePointsCollinear(uniquePts, 1e-6)) {
        result.message = "Collinear or nearly collinear points: cannot fit an ellipse.";
        return result;
    }

    // Normalize coordinates by centroid and RMS scale for numerical stability.
    const Point2D mean = GeometryUtils::computeCentroid(uniquePts);
    double sumSqNorm = 0.0;
    for (const Point2D& p : uniquePts) {
        const double dx = p.x - mean.x;
        const double dy = p.y - mean.y;
        sumSqNorm += dx * dx + dy * dy;
    }
    const double scale = std::sqrt(sumSqNorm / static_cast<double>(uniquePts.size()));
    if (!GeometryUtils::isFinite(scale) || scale <= 1e-9) {
        result.message = "Degenerate point distribution (zero spread).";
        return result;
    }
    const double invScale = 1.0 / scale;

    Mat3 S1 = {};
    Mat3 S2 = {};
    Mat3 S3 = {};

    for (const Point2D& p : uniquePts) {
        const double u = (p.x - mean.x) * invScale;
        const double v = (p.y - mean.y) * invScale;
        const Vec3 d1 = {u * u, u * v, v * v};
        const Vec3 d2 = {u, v, 1.0};

        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                S1[r][c] += d1[r] * d1[c];
                S2[r][c] += d1[r] * d2[c];
                S3[r][c] += d2[r] * d2[c];
            }
        }
    }

    // Solve S3 * T = -S2^T column-by-column.
    Mat3 T = {};
    for (int col = 0; col < 3; ++col) {
        std::vector<std::vector<double>> mat(3, std::vector<double>(3));
        std::vector<double> rhs(3);
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                mat[r][c] = S3[r][c];
            }
            rhs[r] = -S2[col][r];
        }
        std::vector<double> sol;
        if (!GeometryUtils::solveLinearSystem(mat, rhs, sol, 1e-12)) {
            result.message = "Degenerate point configuration (singular scatter block).";
            return result;
        }
        for (int r = 0; r < 3; ++r) {
            T[r][col] = sol[r];
        }
    }

    // Reduced scatter matrix R = S1 + S2 * T
    Mat3 R = S1;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            for (int k = 0; k < 3; ++k) {
                R[r][c] += S2[r][k] * T[k][c];
            }
        }
    }

    // M = C1^{-1} * R where C1^{-1} = [[0, 0, 0.5], [0, -1, 0], [0.5, 0, 0]]
    Mat3 M = {};
    for (int c = 0; c < 3; ++c) {
        M[0][c] = 0.5 * R[2][c];
        M[1][c] = -1.0 * R[1][c];
        M[2][c] = 0.5 * R[0][c];
    }

    const std::vector<double> eigenvalues = realEigenvalues3x3(M);

    bool foundCandidate = false;
    Vec3 bestA1 = {0.0, 0.0, 0.0};
    double bestResidual = std::numeric_limits<double>::max();

    for (double lambda : eigenvalues) {
        Vec3 cand;
        if (!nullVector3x3(M, lambda, cand)) {
            continue;
        }
        const double disc = 4.0 * cand[0] * cand[2] - cand[1] * cand[1];
        if (disc > 1e-9) {
            const double residual = dot3(cand, matVec3(R, cand));
            if (!foundCandidate || residual < bestResidual) {
                foundCandidate = true;
                bestResidual = residual;
                bestA1 = cand;
            }
        }
    }

    if (!foundCandidate) {
        result.message = "Selected points do not define a valid ellipse (parabolic/hyperbolic fit).";
        return result;
    }

    const Vec3 a2 = matVec3(T, bestA1);
    const double A = bestA1[0];
    const double B = bestA1[1];
    const double C = bestA1[2];
    const double D = a2[0];
    const double E = a2[1];
    const double F = a2[2];

    const double denom = B * B - 4.0 * A * C; // negative for an ellipse
    if (std::abs(denom) <= 1e-12) {
        result.message = "Degenerate conic discriminant; cannot recover ellipse center.";
        return result;
    }

    const double uc = (2.0 * C * D - B * E) / denom;
    const double vc = (2.0 * A * E - B * D) / denom;
    const double theta = 0.5 * std::atan2(B, A - C);

    const double cosT = std::cos(theta);
    const double sinT = std::sin(theta);

    const double Aprim = A * cosT * cosT + B * cosT * sinT + C * sinT * sinT;
    const double Cprim = A * sinT * sinT - B * cosT * sinT + C * cosT * cosT;
    const double Fc = A * uc * uc + B * uc * vc + C * vc * vc + D * uc + E * vc + F;

    if (std::abs(Aprim) <= 1e-12 || std::abs(Cprim) <= 1e-12) {
        result.message = "Degenerate ellipse principal curvature.";
        return result;
    }

    const double auSq = -Fc / Aprim;
    const double buSq = -Fc / Cprim;

    if (!GeometryUtils::isFinite(auSq) ||
        !GeometryUtils::isFinite(buSq) ||
        auSq <= 1e-9 ||
        buSq <= 1e-9) {
        result.message = "Invalid ellipse axes (imaginary or zero semi-axis).";
        return result;
    }

    double semiMajor = scale * std::sqrt(auSq);
    double semiMinor = scale * std::sqrt(buSq);
    double angle = theta;

    if (semiMinor > semiMajor) {
        std::swap(semiMajor, semiMinor);
        angle += 0.5 * kPi;
    }

    // Normalize angle to [-pi/2, pi/2)
    while (angle >= 0.5 * kPi) angle -= kPi;
    while (angle < -0.5 * kPi) angle += kPi;

    const double cx = mean.x + scale * uc;
    const double cy = mean.y + scale * vc;

    if (!GeometryUtils::isFinite(cx) ||
        !GeometryUtils::isFinite(cy) ||
        !GeometryUtils::isFinite(semiMajor) ||
        !GeometryUtils::isFinite(semiMinor) ||
        semiMajor > kMaxReasonableAxis) {
        result.message = "Unstable ellipse fit (poorly distributed points exceed axis bounds).";
        return result;
    }

    // Compute Sampson RMS error (first-order geometric approximation to point-ellipse distance).
    double sumSqSampson = 0.0;
    const double cosA = std::cos(angle);
    const double sinA = std::sin(angle);
    const double invA2 = 1.0 / (semiMajor * semiMajor);
    const double invB2 = 1.0 / (semiMinor * semiMinor);

    for (const Point2D& p : uniquePts) {
        const double dx = p.x - cx;
        const double dy = p.y - cy;
        const double lx = dx * cosA + dy * sinA;
        const double ly = -dx * sinA + dy * cosA;
        const double fVal = lx * lx * invA2 + ly * ly * invB2 - 1.0;
        const double gx = 2.0 * lx * invA2;
        const double gy = 2.0 * ly * invB2;
        const double gradNorm = std::hypot(gx, gy);
        const double sampson = (gradNorm > 1e-12) ? (fVal / gradNorm) : 0.0;
        sumSqSampson += sampson * sampson;
    }

    result.valid = true;
    result.center = Point2D(cx, cy);
    result.semiMajor = semiMajor;
    result.semiMinor = semiMinor;
    result.angleRadians = angle;
    result.rmsSampsonError = std::sqrt(sumSqSampson / static_cast<double>(uniquePts.size()));

    const double angleDeg = angle * (180.0 / kPi);
    char buf[192];
    std::snprintf(
        buf,
        sizeof(buf),
        "Best-Fit Ellipse (%zu pts): center (%.1f, %.1f), a=%.1f, b=%.1f, rot=%.1f deg, err=%.2f px",
        uniquePts.size(),
        result.center.x,
        result.center.y,
        result.semiMajor,
        result.semiMinor,
        angleDeg,
        result.rmsSampsonError);
    result.message = buf;

    return result;
}

} // namespace articulus
