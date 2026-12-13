/**
 * @file MyCanvas.h
 * @brief Problem 2 canvas handling point selection toggling and best-fit circle rendering.
 */
#ifndef ARTICULUS_PROBLEM2_MYCANVAS_H
#define ARTICULUS_PROBLEM2_MYCANVAS_H

#include "../Common/Canvas.h"
#include "../Common/CoordinateMapper.h"
#include "../Common/GridModel.h"
#include "CircleFitter.h"

#include <string>

namespace articulus {

/**
 * @brief Interactive canvas for Problem 2 (Best-Fit Circle).
 *
 * Controls:
 *   - Left Mouse Click: Toggle nearest grid point between gray and blue.
 *   - G: Generate and display least-squares best-fit circle.
 *   - C: Clear all selected points and remove the fitted circle.
 *   - ESC: Exit application.
 */
class MyCanvas : public Canvas {
public:
    MyCanvas(int width = 760, int height = 780);

protected:
    void onDisplay() override;
    void onReshape(int width, int height) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onKeyboard(unsigned char key, int x, int y) override;

private:
    void generateFit();
    void clearAll();
    void renderGrid() const;
    void renderFittedCircle() const;
    void renderHud() const;

    CoordinateMapper mapper_;
    GridModel grid_;
    CircleFitResult fitResult_;
    std::string statusText_;
};

} // namespace articulus

#endif // ARTICULUS_PROBLEM2_MYCANVAS_H
