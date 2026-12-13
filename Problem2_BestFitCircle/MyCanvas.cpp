/**
 * @file MyCanvas.cpp
 * @brief Implementation of Problem 2 interactive canvas.
 */
#include "MyCanvas.h"

#include <cstdio>

namespace articulus {

MyCanvas::MyCanvas(int width, int height)
    : Canvas(width, height, "Articulus - Problem 2: Best-Fit Circle"),
      mapper_(width, height),
      grid_(mapper_),
      statusText_("Click grid points to select/deselect. Press G to fit circle, C to clear.") {}

void MyCanvas::onDisplay() {
    clear();
    renderGrid();
    renderFittedCircle();
    renderHud();
    swapBuffers();
}

void MyCanvas::onReshape(int width, int height) {
    Canvas::onReshape(width, height);
    mapper_.updateCanvasSize(width, height);
    grid_.rebuildLayout(mapper_);
    // Re-fit if a circle was previously displayed so it stays aligned after resize.
    if (fitResult_.valid) {
        fitResult_ = CircleFitter::fit(grid_.getSelectedCoordinates());
    }
    requestRedraw();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }

    const double pickThreshold = 0.42 * mapper_.getSpacing();
    const int idx = grid_.findNearestPoint(
        static_cast<double>(x),
        static_cast<double>(y),
        pickThreshold);

    if (idx >= 0) {
        grid_.toggleSelection(idx);
        // Clear stale fit if user modifies selection (user presses G to re-compute).
        fitResult_ = CircleFitResult();

        char buf[128];
        std::snprintf(
            buf,
            sizeof(buf),
            "Selected points: %zu. Press G to generate best-fit circle, C to clear.",
            grid_.getSelectedCount());
        statusText_ = buf;
        requestRedraw();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y) {
    if (key == 'g' || key == 'G') {
        generateFit();
        return;
    }
    if (key == 'c' || key == 'C') {
        clearAll();
        return;
    }
    Canvas::onKeyboard(key, x, y);
}

void MyCanvas::generateFit() {
    const std::vector<Point2D> selected = grid_.getSelectedCoordinates();
    fitResult_ = CircleFitter::fit(selected);
    statusText_ = fitResult_.message;
    std::printf("[Problem 2] %s\n", fitResult_.message.c_str());
    std::fflush(stdout);
    requestRedraw();
}

void MyCanvas::clearAll() {
    grid_.clearSelection();
    fitResult_ = CircleFitResult();
    statusText_ = "Grid cleared. Click grid points to select, then press G.";
    requestRedraw();
}

void MyCanvas::renderGrid() const {
    const auto& points = grid_.getPoints();
    for (const GridPoint& pt : points) {
        if (pt.selected) {
            drawPoint(pt.x, pt.y, 0.08f, 0.38f, 0.90f, 9.5f);
        } else {
            drawPoint(pt.x, pt.y, 0.58f, 0.58f, 0.58f, 6.0f);
        }
    }
}

void MyCanvas::renderFittedCircle() const {
    if (!fitResult_.valid) {
        return;
    }

    // Center marker
    drawPoint(fitResult_.center.x, fitResult_.center.y, 0.85f, 0.15f, 0.15f, 5.5f);

    // Best-fit circle in red
    drawCircle(
        fitResult_.center.x,
        fitResult_.center.y,
        fitResult_.radius,
        0.86f,
        0.16f,
        0.16f,
        2.5f);
}

void MyCanvas::renderHud() const {
    drawText(18.0, 24.0, "Problem 2: Least-Squares Best-Fit Circle (20x20 Grid)", 0.10f, 0.10f, 0.10f);
    drawText(18.0, 42.0, statusText_, 0.25f, 0.25f, 0.25f);
    drawText(
        18.0,
        static_cast<double>(getHeight()) - 16.0,
        "[Click] Toggle Point | [G] Generate Best-Fit Circle | [C] Clear Grid | [ESC] Exit",
        0.35f,
        0.35f,
        0.35f);
}

} // namespace articulus
