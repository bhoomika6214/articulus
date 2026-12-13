/**
 * @file MyCanvas.h
 * @brief Extra Credit canvas extending Problem 2 to fit and render rotated ellipses.
 */
#ifndef ARTICULUS_EXTRA_MYCANVAS_H
#define ARTICULUS_EXTRA_MYCANVAS_H

#include "../Common/Canvas.h"
#include "../Common/CoordinateMapper.h"
#include "../Common/GridModel.h"
#include "EllipseFitter.h"

#include <string>

namespace articulus {

/**
 * @brief Interactive canvas for Extra Credit (Best-Fit Ellipse).
 *
 * Controls:
 *   - Left Mouse Click: Toggle nearest grid point between gray and blue.
 *   - G: Generate and display constrained least-squares best-fit ellipse.
 *   - C: Clear all selected points and remove the fitted ellipse.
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
    void renderFittedEllipse() const;
    void renderHud() const;

    CoordinateMapper mapper_;
    GridModel grid_;
    EllipseFitResult fitResult_;
    std::string statusText_;
};

} // namespace articulus

#endif // ARTICULUS_EXTRA_MYCANVAS_H
