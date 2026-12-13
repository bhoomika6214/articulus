/**
 * @file test_suite.cpp
 * @brief Automated unit and edge-case test suite for Articulus C++ Assignment.
 */
#include "../Common/CoordinateMapper.h"
#include "../Common/GeometryUtils.h"
#include "../Common/GridModel.h"
#include "../Problem1_CircleRasterization/CircleRasterizer.h"
#include "../Problem2_BestFitCircle/CircleFitter.h"
#include "../Extra_Credit/EllipseFitter.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>

using namespace articulus;

namespace {

constexpr double kPi = 3.14159265358979323846;

#define CHECK(cond, msg)                                                     \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::fprintf(stderr, "[FAIL] %s (line %d): %s\n", __FILE__, __LINE__, msg); \
            return false;                                                    \
        }                                                                    \
    } while (false)

bool testGridAndCoordinateMapper() {
    CoordinateMapper mapper(760, 780);
    GridModel grid(mapper);

    CHECK(grid.getPoints().size() == 400, "Grid must have exactly 400 points");
    CHECK(grid.getSelectedCount() == 0, "All points must start unselected");

    const double spacing = mapper.getSpacing();
    CHECK(spacing > 20.0, "Spacing must be positive");

    // Verify uniform spacing between adjacent points
    const auto& pts = grid.getPoints();
    const double dx = pts[1].x - pts[0].x;
    const double dy = pts[20].y - pts[0].y;
    CHECK(std::abs(dx - spacing) < 1e-9, "Horizontal spacing mismatch");
    CHECK(std::abs(dy - spacing) < 1e-9, "Vertical spacing mismatch");

    // Verify nearest point picking and miss threshold
    const int hitIdx = grid.findNearestPoint(pts[42].x + 2.0, pts[42].y - 2.0, 0.42 * spacing);
    CHECK(hitIdx == 42, "Nearest point hit mismatch");

    const int missIdx = grid.findNearestPoint(0.0, 0.0, 0.42 * spacing);
    CHECK(missIdx == -1, "Click outside grid should return -1");

    // Toggle selection and verify preservation on resize
    CHECK(grid.toggleSelection(42), "Toggle selection failed");
    CHECK(grid.getSelectedCount() == 1, "Selected count should be 1");

    mapper.updateCanvasSize(900, 700);
    grid.rebuildLayout(mapper);
    CHECK(grid.getPoints()[42].selected, "Selection state must persist across resize");

    grid.clearSelection();
    CHECK(grid.getSelectedCount() == 0, "Clear selection failed");
    return true;
}

bool testProblem1CircleRasterizer() {
    CoordinateMapper mapper(760, 780);
    GridModel grid(mapper);
    const double spacing = mapper.getSpacing();
    const auto& pts = grid.getPoints();

    // 1. Zero and negative radius
    {
        auto res0 = CircleRasterizer::rasterize(Point2D(380.0, 390.0), 0.0, grid, spacing);
        CHECK(!res0.valid && !res0.hasBounds && res0.selectedIndices.empty(),
              "Zero radius must produce invalid/empty result without crash");

        auto resNeg = CircleRasterizer::rasterize(Point2D(380.0, 390.0), -10.0, grid, spacing);
        CHECK(!resNeg.valid && resNeg.selectedIndices.empty(),
              "Negative radius must be rejected");
    }

    // 2. Tiny circle between grid points (empty selection)
    {
        const Point2D mid(0.5 * (pts[0].x + pts[21].x), 0.5 * (pts[0].y + pts[21].y));
        auto resEmpty = CircleRasterizer::rasterize(mid, 0.1 * spacing, grid, spacing);
        CHECK(resEmpty.valid && !resEmpty.hasBounds && resEmpty.selectedIndices.empty(),
              "Tiny circle missing grid points must safely yield empty selection");
    }

    // 3. Standard circles & boundary circles (200 randomized tests)
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> centerDist(pts[0].x + 3.0 * spacing, pts[399].x - 3.0 * spacing);
    std::uniform_real_distribution<double> radiusDist(1.5 * spacing, 5.0 * spacing);

    for (int trial = 0; trial < 200; ++trial) {
        const Point2D center(centerDist(rng), centerDist(rng));
        const double radius = radiusDist(rng);
        auto res = CircleRasterizer::rasterize(center, radius, grid, spacing);
        CHECK(res.valid && res.hasBounds && !res.selectedIndices.empty(),
              "Interior circle must select perimeter points");
        CHECK(res.innerRadius <= res.outerRadius + 1e-9,
              "innerRadius must be <= outerRadius");

        // Verify no interior filling: every selected point must lie within 0.5*spacing of radius
        for (int idx : res.selectedIndices) {
            const double d = GeometryUtils::distance(center, Point2D(pts[idx].x, pts[idx].y));
            CHECK(std::abs(d - radius) <= 0.5 * spacing + 1e-6,
                  "Selected point exceeded half-spacing radial error bound");
        }
    }

    // 4. Boundary-crossing large circle
    {
        auto resEdge = CircleRasterizer::rasterize(Point2D(pts[0].x, pts[0].y), 6.5 * spacing, grid, spacing);
        CHECK(resEdge.valid && resEdge.hasBounds && !resEdge.selectedIndices.empty(),
              "Boundary circle should still rasterize visible arc");
    }

    return true;
}

bool testProblem2CircleFitter() {
    // 1. Invalid inputs: 0, 1, 2 points
    CHECK(!CircleFitter::fit({}).valid, "0 points must fail");
    CHECK(!CircleFitter::fit({{100.0, 100.0}}).valid, "1 point must fail");
    CHECK(!CircleFitter::fit({{100.0, 100.0}, {200.0, 200.0}}).valid, "2 points must fail");

    // 2. Repeated / duplicate points
    CHECK(!CircleFitter::fit({{100.0, 100.0}, {100.0, 100.0}, {200.0, 200.0}}).valid,
          "Duplicate points with < 3 distinct must fail");

    // 3. Collinear points (horizontal, vertical, diagonal)
    CHECK(!CircleFitter::fit({{100.0, 200.0}, {150.0, 200.0}, {200.0, 200.0}, {250.0, 200.0}}).valid,
          "Horizontal collinear points must fail");
    CHECK(!CircleFitter::fit({{200.0, 100.0}, {200.0, 150.0}, {200.0, 200.0}}).valid,
          "Vertical collinear points must fail");
    CHECK(!CircleFitter::fit({{100.0, 100.0}, {200.0, 200.0}, {300.0, 300.0}, {400.0, 400.0}}).valid,
          "Diagonal collinear points must fail");

    // 4. Nearly collinear points
    CHECK(!CircleFitter::fit({{100.0, 100.0}, {300.0, 100.0001}, {500.0, 100.0}}).valid,
          "Nearly collinear points must be rejected");

    // 5. Exact points on circle (center=(350, 410), r=145)
    {
        std::vector<Point2D> circlePts;
        const double cx = 350.0;
        const double cy = 410.0;
        const double r = 145.0;
        for (int i = 0; i < 12; ++i) {
            const double ang = (2.0 * kPi * i) / 12.0;
            circlePts.emplace_back(cx + r * std::cos(ang), cy + r * std::sin(ang));
        }
        auto fit = CircleFitter::fit(circlePts);
        CHECK(fit.valid, "Exact circle points must produce valid fit");
        CHECK(std::abs(fit.center.x - cx) < 1e-6, "Fitted center X mismatch");
        CHECK(std::abs(fit.center.y - cy) < 1e-6, "Fitted center Y mismatch");
        CHECK(std::abs(fit.radius - r) < 1e-6, "Fitted radius mismatch");
        CHECK(fit.rmsError < 1e-6, "Exact circle RMS error should be ~0");
    }

    // 6. Grid-quantized points from Problem 1 fed back into Problem 2
    {
        CoordinateMapper mapper(760, 780);
        GridModel grid(mapper);
        const Point2D trueCenter(380.0, 390.0);
        const double trueRadius = 5.0 * mapper.getSpacing();
        auto rast = CircleRasterizer::rasterize(trueCenter, trueRadius, grid, mapper.getSpacing());
        grid.setSelectedIndices(rast.selectedIndices);
        auto fit = CircleFitter::fit(grid.getSelectedCoordinates());
        CHECK(fit.valid, "Grid-quantized circle points must fit validly");
        CHECK(GeometryUtils::distance(fit.center, trueCenter) < 0.5 * mapper.getSpacing(),
              "Grid-quantized fitted center drifted too far");
        CHECK(std::abs(fit.radius - trueRadius) < 0.5 * mapper.getSpacing(),
              "Grid-quantized fitted radius drifted too far");
    }

    return true;
}

std::vector<Point2D> sampleEllipse(
    double cx,
    double cy,
    double a,
    double b,
    double angleRad,
    int n) {
    std::vector<Point2D> pts;
    const double cosA = std::cos(angleRad);
    const double sinA = std::sin(angleRad);
    for (int i = 0; i < n; ++i) {
        const double t = (2.0 * kPi * i) / static_cast<double>(n);
        const double lx = a * std::cos(t);
        const double ly = b * std::sin(t);
        pts.emplace_back(cx + lx * cosA - ly * sinA, cy + lx * sinA + ly * cosA);
    }
    return pts;
}

bool testExtraCreditEllipseFitter() {
    // 1. Insufficient and collinear inputs
    CHECK(!EllipseFitter::fit({{0, 0}, {10, 0}, {10, 10}, {0, 10}}).valid,
          "Fewer than 5 points must fail");
    CHECK(!EllipseFitter::fit({{0, 0}, {10, 10}, {20, 20}, {30, 30}, {40, 40}}).valid,
          "5 collinear points must fail");

    // 2. Horizontal ellipse
    {
        auto pts = sampleEllipse(380.0, 390.0, 200.0, 90.0, 0.0, 16);
        auto res = EllipseFitter::fit(pts);
        CHECK(res.valid, "Horizontal ellipse must fit");
        CHECK(std::abs(res.center.x - 380.0) < 1e-4, "Horiz center X mismatch");
        CHECK(std::abs(res.center.y - 390.0) < 1e-4, "Horiz center Y mismatch");
        CHECK(std::abs(res.semiMajor - 200.0) < 1e-4, "Horiz semiMajor mismatch");
        CHECK(std::abs(res.semiMinor - 90.0) < 1e-4, "Horiz semiMinor mismatch");
        CHECK(res.rmsSampsonError < 1e-4, "Horiz error should be ~0");
    }

    // 3. Vertical ellipse
    {
        auto pts = sampleEllipse(320.0, 410.0, 210.0, 85.0, kPi * 0.5, 16);
        auto res = EllipseFitter::fit(pts);
        CHECK(res.valid, "Vertical ellipse must fit");
        CHECK(std::abs(res.center.x - 320.0) < 1e-4, "Vert center X mismatch");
        CHECK(std::abs(res.center.y - 410.0) < 1e-4, "Vert center Y mismatch");
        CHECK(std::abs(res.semiMajor - 210.0) < 1e-4, "Vert semiMajor mismatch");
        CHECK(std::abs(res.semiMinor - 85.0) < 1e-4, "Vert semiMinor mismatch");
    }

    // 4. Rotated ellipse (35 degrees)
    {
        const double targetAngle = 35.0 * kPi / 180.0;
        auto pts = sampleEllipse(400.0, 360.0, 180.0, 75.0, targetAngle, 14);
        auto res = EllipseFitter::fit(pts);
        CHECK(res.valid, "Rotated ellipse must fit");
        CHECK(std::abs(res.center.x - 400.0) < 1e-4, "Rotated center X mismatch");
        CHECK(std::abs(res.center.y - 360.0) < 1e-4, "Rotated center Y mismatch");
        CHECK(std::abs(res.semiMajor - 180.0) < 1e-4, "Rotated semiMajor mismatch");
        CHECK(std::abs(res.semiMinor - 75.0) < 1e-4, "Rotated semiMinor mismatch");
        CHECK(std::abs(res.angleRadians - targetAngle) < 1e-4, "Rotated angle mismatch");
    }

    // 5. Nearly circular ellipse
    {
        auto pts = sampleEllipse(380.0, 390.0, 150.0, 148.0, 0.4, 20);
        auto res = EllipseFitter::fit(pts);
        CHECK(res.valid, "Nearly circular ellipse must fit");
        CHECK(std::abs(res.semiMajor - 150.0) < 1e-3, "Nearly circular semiMajor mismatch");
        CHECK(std::abs(res.semiMinor - 148.0) < 1e-3, "Nearly circular semiMinor mismatch");
    }

    // 6. Poorly distributed (single-arc / clustered) points must not crash or return NaN
    {
        std::vector<Point2D> poorlyDist = {
            {100.0, 100.0}, {101.0, 100.0}, {102.0, 100.1}, {103.0, 100.2}, {104.0, 100.4}
        };
        auto res = EllipseFitter::fit(poorlyDist);
        if (res.valid) {
            CHECK(GeometryUtils::isFinite(res.semiMajor) && GeometryUtils::isFinite(res.semiMinor),
                  "Result must be finite if valid");
        }
    }

    return true;
}

} // namespace

int main() {
    std::printf("Running Articulus C++ Assignment Test Suite...\n");
    if (!testGridAndCoordinateMapper()) return 1;
    std::printf("[PASS] GridModel & CoordinateMapper\n");

    if (!testProblem1CircleRasterizer()) return 1;
    std::printf("[PASS] Problem 1 - CircleRasterizer\n");

    if (!testProblem2CircleFitter()) return 1;
    std::printf("[PASS] Problem 2 - CircleFitter\n");

    if (!testExtraCreditEllipseFitter()) return 1;
    std::printf("[PASS] Extra Credit - EllipseFitter\n");

    std::printf("ALL TESTS PASSED!\n");
    return 0;
}
