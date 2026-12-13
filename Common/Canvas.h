/**
 * @file Canvas.h
 * @brief Base OpenGL/GLUT Canvas wrapper with mouse-motion callback support.
 */
#ifndef ARTICULUS_COMMON_CANVAS_H
#define ARTICULUS_COMMON_CANVAS_H

#include "glut.h"
#include <string>

namespace articulus {

/**
 * @brief Base class wrapping GLUT initialization, rendering helpers, and event callbacks.
 *
 * Uses a singleton active instance pointer to route static C-style GLUT callbacks
 * to virtual member methods in subclasses such as MyCanvas.
 *
 * Coordinate system: top-left origin (0, 0), +X right, +Y down, matching GLUT mouse (x, y).
 */
class Canvas {
public:
    Canvas(int width = 760, int height = 760, const std::string& title = "Articulus Canvas");
    virtual ~Canvas();

    Canvas(const Canvas&) = delete;
    Canvas& operator=(const Canvas&) = delete;

    /**
     * @brief Initializes GLUT, creates the window, and registers all callbacks
     *        including glutMotionFunc for continuous mouse dragging.
     */
    void init(int argc, char** argv);

    /**
     * @brief Enters the GLUT main event loop.
     */
    void run();

    /**
     * @brief Requests a window redraw on the next event loop iteration.
     */
    void requestRedraw() const;

    /**
     * @brief Clears color buffer to white.
     */
    void clear() const;

    /**
     * @brief Swaps front and back buffers after rendering.
     */
    void swapBuffers() const;

    /**
     * @brief Draws a filled circular point at (x, y) with the given RGB color and pixel size.
     */
    void drawPoint(double x, double y, float r, float g, float b, float size = 7.0f) const;

    /**
     * @brief Draws a circle outline using 72 line-loop segments and restores glLineWidth(1.0f).
     */
    void drawCircle(
        double cx,
        double cy,
        double radius,
        float r,
        float g,
        float b,
        float lineWidth = 1.5f,
        int segments = 72) const;

    /**
     * @brief Draws a rotated 2D ellipse outline using OpenGL GL_LINE_LOOP.
     */
    void drawEllipse(
        double cx,
        double cy,
        double semiMajor,
        double semiMinor,
        double angleRadians,
        float r,
        float g,
        float b,
        float lineWidth = 2.0f,
        int segments = 120) const;

    /**
     * @brief Draws bitmap text at (x, y) for status messages and controls legend.
     */
    void drawText(double x, double y, const std::string& text, float r = 0.2f, float g = 0.2f, float b = 0.2f) const;

    int getWidth() const { return width_; }
    int getHeight() const { return height_; }

protected:
    virtual void onDisplay() = 0;
    virtual void onReshape(int width, int height);
    virtual void onMouseButton(int button, int state, int x, int y);
    virtual void onMouseMotion(int x, int y);
    virtual void onKeyboard(unsigned char key, int x, int y);

private:
    static void displayCallback();
    static void reshapeCallback(int width, int height);
    static void mouseButtonCallback(int button, int state, int x, int y);
    static void mouseMotionCallback(int x, int y);
    static void keyboardCallback(unsigned char key, int x, int y);

    static Canvas* activeInstance_;

    int width_;
    int height_;
    std::string title_;
};

} // namespace articulus

#endif // ARTICULUS_COMMON_CANVAS_H
