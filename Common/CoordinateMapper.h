/**
 * @file CoordinateMapper.h
 * @brief Converts between logical (row, col) grid indices and canvas pixel coordinates.
 */
#ifndef ARTICULUS_COMMON_COORDINATE_MAPPER_H
#define ARTICULUS_COMMON_COORDINATE_MAPPER_H

#include "GeometryUtils.h"

namespace articulus {

/**
 * @brief Manages mapping between the 20 x 20 logical grid and canvas pixels.
 *
 * Keeps the grid centered and square inside the canvas with uniform horizontal
 * and vertical spacing so Euclidean circles appear undistorted in both spaces.
 */
class CoordinateMapper {
public:
    static constexpr int kGridRows = 20;
    static constexpr int kGridCols = 20;
    static constexpr int kTotalPoints = kGridRows * kGridCols;
    static constexpr double kDefaultMargin = 65.0;

    CoordinateMapper(int canvasWidth = 720, int canvasHeight = 720, double margin = kDefaultMargin);

    /**
     * @brief Recalculates grid origin and spacing when the window resizes.
     */
    void updateCanvasSize(int canvasWidth, int canvasHeight);

    /**
     * @brief Converts an integer grid cell (row, col) into canvas pixel coordinates.
     */
    Point2D gridToCanvas(int row, int col) const;

    /**
     * @brief Converts fractional grid coordinates into canvas pixel coordinates.
     */
    Point2D gridFloatToCanvas(double row, double col) const;

    /**
     * @brief Converts canvas pixel coordinates into fractional (row, col) indices.
     */
    Point2D canvasToGridFloat(double x, double y) const;

    double getStartX() const { return startX_; }
    double getStartY() const { return startY_; }
    double getSpacing() const { return spacing_; }
    int getCanvasWidth() const { return canvasWidth_; }
    int getCanvasHeight() const { return canvasHeight_; }

private:
    void recalculate();

    int canvasWidth_;
    int canvasHeight_;
    double margin_;
    double startX_;
    double startY_;
    double spacing_;
};

} // namespace articulus

#endif // ARTICULUS_COMMON_COORDINATE_MAPPER_H
