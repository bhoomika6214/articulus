/**
 * @file MyCanvas.cpp
 * @brief Implementation of Problem 1 interactive canvas and rendering sequence.
 */
#include "MyCanvas.h"

#include <cstdio>

namespace articulus {

MyCanvas::MyCanvas(int width, int height)
    : Canvas(width, height, "Articulus - Problem 1: Circle Rasterization"),
      mapper_(width, height),
      grid_(mapper_),
      isDragging_(false),
      dragCenter_(0.0, 0.0),
      dragRadius_(0.0),
      statusText_("Drag with Left Mouse Button to draw a circle. Press C to clear, ESC to exit.") {}

void MyCanvas::resetState() {
    isDragging_ = false;
    dragRadius_ = 0.0;
    result_ = RasterizationResult();
    grid_.clearSelection();
}

void MyCanvas::onDisplay() {
    clear();
    renderGrid();
    renderCircles();
    renderHud();
    swapBuffers();
}

void MyCanvas::onReshape(int width, int height) {
    Canvas::onReshape(width, height);
    mapper_.updateCanvasSize(width, height);
    grid_.rebuildLayout(mapper_);
    // Re-rasterize if a valid circle already existed so visual bounds stay consistent.
    if (result_.valid) {
        result_ = CircleRasterizer::rasterize(
            result_.center,
            result_.originalRadius,
            grid_,
            mapper_.getSpacing());
        grid_.setSelectedIndices(result_.selectedIndices);
    }
    requestRedraw();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    const Point2D mousePos(static_cast<double>(x), static_cast<double>(y));

    if (state == GLUT_DOWN) {
        // Reset previous result and preserve exact (unsnapped) mouse-down center.
        resetState();
        isDragging_ = true;
        dragCenter_ = mousePos;
        dragRadius_ = 0.0;
        statusText_ = "Dragging... release mouse button to rasterize circle.";
        requestRedraw();
    } else if (state == GLUT_UP && isDragging_) {
        isDragging_ = false;
        dragRadius_ = GeometryUtils::distance(dragCenter_, mousePos);

        if (dragRadius_ <= 1.0) {
            statusText_ = "Radius too small (zero-radius click ignored). Drag to draw a circle.";
            requestRedraw();
            return;
        }

        result_ = CircleRasterizer::rasterize(
            dragCenter_,
            dragRadius_,
            grid_,
            mapper_.getSpacing());
        grid_.setSelectedIndices(result_.selectedIndices);

        char buf[192];
        if (result_.hasBounds) {
            std::snprintf(
                buf,
                sizeof(buf),
                "Selected: %zu pts | r = %.1f px | r_inner = %.1f px | r_outer = %.1f px",
                result_.selectedIndices.size(),
                result_.originalRadius,
                result_.innerRadius,
                result_.outerRadius);
        } else {
            std::snprintf(
                buf,
                sizeof(buf),
                "Circle (r = %.1f px) missed all grid points (empty selection).",
                result_.originalRadius);
        }
        statusText_ = buf;
        requestRedraw();
    }
}

void MyCanvas::onMouseMotion(int x, int y) {
    if (!isDragging_) {
        return;
    }
    const Point2D currentPos(static_cast<double>(x), static_cast<double>(y));
    dragRadius_ = GeometryUtils::distance(dragCenter_, currentPos);
    requestRedraw();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y) {
    if (key == 'c' || key == 'C' || key == 'r' || key == 'R') {
        resetState();
        statusText_ = "Grid cleared. Drag with Left Mouse Button to draw a new circle.";
        requestRedraw();
        return;
    }
    Canvas::onKeyboard(key, x, y);
}

void MyCanvas::renderGrid() const {
    const auto& points = grid_.getPoints();
    for (const GridPoint& pt : points) {
        if (pt.selected) {
            // Selected grid points in Blue
            drawPoint(pt.x, pt.y, 0.08f, 0.38f, 0.90f, 9.0f);
        } else {
            // Initial/unselected grid points in Gray
            drawPoint(pt.x, pt.y, 0.58f, 0.58f, 0.58f, 6.0f);
        }
    }
}

void MyCanvas::renderCircles() const {
    if (isDragging_) {
        if (dragRadius_ > 0.5) {
            drawCircle(dragCenter_.x, dragCenter_.y, dragRadius_, 0.12f, 0.42f, 0.92f, 2.5f);
        }
        drawPoint(dragCenter_.x, dragCenter_.y, 0.12f, 0.42f, 0.92f, 5.0f);
        return;
    }

    if (!result_.valid) {
        return;
    }

    // Draw exact original center marker
    drawPoint(result_.center.x, result_.center.y, 0.10f, 0.35f, 0.85f, 5.0f);

    // Original circle in thick blue
    drawCircle(
        result_.center.x,
        result_.center.y,
        result_.originalRadius,
        0.08f,
        0.35f,
        0.88f,
        3.0f);

    // Inner and outer circles in thin red
    if (result_.hasBounds) {
        drawCircle(
            result_.center.x,
            result_.center.y,
            result_.innerRadius,
            0.88f,
            0.16f,
            0.16f,
            1.25f);
        drawCircle(
            result_.center.x,
            result_.center.y,
            result_.outerRadius,
            0.88f,
            0.16f,
            0.16f,
            1.25f);
    }
}

void MyCanvas::renderHud() const {
    drawText(18.0, 24.0, "Problem 1: Circle Rasterization (20x20 Grid)", 0.10f, 0.10f, 0.10f);
    drawText(18.0, 42.0, statusText_, 0.25f, 0.25f, 0.25f);
    drawText(
        18.0,
        static_cast<double>(getHeight()) - 16.0,
        "Blue thick: Original circle | Red thin: Inner & Outer bounds | [C] Clear | [ESC] Exit",
        0.35f,
        0.35f,
        0.35f);
}

} // namespace articulus
