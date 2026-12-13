/**
 * @file MyCanvas.h
 * @brief Problem 1 canvas handling mouse drag circle drawing and rasterization display.
 */
#ifndef ARTICULUS_PROBLEM1_MYCANVAS_H
#define ARTICULUS_PROBLEM1_MYCANVAS_H

#include "../Common/Canvas.h"
#include "../Common/CoordinateMapper.h"
#include "../Common/GeometryUtils.h"
#include "../Common/GridModel.h"
#include "CircleRasterizer.h"

#include <string>

namespace articulus {

/**
 * @brief Interactive canvas for Problem 1 (Circle Rasterization).
 *
 * Controls:
 *   - Left Mouse Drag: Draw circle (mouse-down sets exact center, drag updates radius,
 *                      mouse-up rasterizes onto the 20x20 grid).
 *   - C / R: Clear current circle and reset grid points to gray.
 *   - ESC: Exit application.
 */
class MyCanvas : public Canvas {
public:
    MyCanvas(int width = 760, int height = 780);

protected:
    void onDisplay() override;
    void onReshape(int width, int height) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
    void onKeyboard(unsigned char key, int x, int y) override;

private:
    void resetState();
    void renderGrid() const;
    void renderCircles() const;
    void renderHud() const;

    CoordinateMapper mapper_;
    GridModel grid_;

    bool isDragging_;
    Point2D dragCenter_;
    double dragRadius_;
    RasterizationResult result_;
    std::string statusText_;
};

} // namespace articulus

#endif // ARTICULUS_PROBLEM1_MYCANVAS_H
