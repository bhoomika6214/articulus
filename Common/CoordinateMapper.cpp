/**
 * @file CoordinateMapper.cpp
 * @brief Implementation of grid-to-canvas coordinate conversions.
 */
#include "CoordinateMapper.h"

#include <algorithm>

namespace articulus {

CoordinateMapper::CoordinateMapper(int canvasWidth, int canvasHeight, double margin)
    : canvasWidth_(std::max(1, canvasWidth)),
      canvasHeight_(std::max(1, canvasHeight)),
      margin_(std::max(10.0, margin)),
      startX_(0.0),
      startY_(0.0),
      spacing_(1.0) {
    recalculate();
}

void CoordinateMapper::updateCanvasSize(int canvasWidth, int canvasHeight) {
    canvasWidth_ = std::max(1, canvasWidth);
    canvasHeight_ = std::max(1, canvasHeight);
    recalculate();
}

void CoordinateMapper::recalculate() {
    const double minDim = static_cast<double>(std::min(canvasWidth_, canvasHeight_));
    // Ensure usable interior space even if the window is shrunk aggressively.
    const double effectiveMargin = std::min(margin_, minDim * 0.2);
    const double gridSpan = std::max(20.0, minDim - 2.0 * effectiveMargin);

    spacing_ = gridSpan / static_cast<double>(kGridCols - 1);
    startX_ = (static_cast<double>(canvasWidth_) - gridSpan) * 0.5;
    startY_ = (static_cast<double>(canvasHeight_) - gridSpan) * 0.5;
}

Point2D CoordinateMapper::gridToCanvas(int row, int col) const {
    return Point2D(
        startX_ + static_cast<double>(col) * spacing_,
        startY_ + static_cast<double>(row) * spacing_);
}

Point2D CoordinateMapper::gridFloatToCanvas(double row, double col) const {
    return Point2D(
        startX_ + col * spacing_,
        startY_ + row * spacing_);
}

Point2D CoordinateMapper::canvasToGridFloat(double x, double y) const {
    const double col = (x - startX_) / spacing_;
    const double row = (y - startY_) / spacing_;
    // Point2D carries (col, row) or caller uses x->col, y->row; return (col, row).
    return Point2D(col, row);
}

} // namespace articulus
