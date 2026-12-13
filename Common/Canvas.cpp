/**
 * @file Canvas.cpp
 * @brief Implementation of the GLUT/OpenGL Canvas wrapper.
 */
#include "Canvas.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace articulus {

namespace {
constexpr double kTwoPi = 6.28318530717958647692;
} // namespace

Canvas* Canvas::activeInstance_ = nullptr;

Canvas::Canvas(int width, int height, const std::string& title)
    : width_(std::max(100, width)),
      height_(std::max(100, height)),
      title_(title) {
    activeInstance_ = this;
}

Canvas::~Canvas() {
    if (activeInstance_ == this) {
        activeInstance_ = nullptr;
    }
}

void Canvas::init(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(width_, height_);
    glutInitWindowPosition(100, 80);
    glutCreateWindow(title_.c_str());

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutMouseFunc(mouseButtonCallback);
    glutMotionFunc(mouseMotionCallback); // Essential for continuous drag tracking
    glutKeyboardFunc(keyboardCallback);
}

void Canvas::run() {
    glutMainLoop();
}

void Canvas::requestRedraw() const {
    glutPostRedisplay();
}

void Canvas::clear() const {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Canvas::swapBuffers() const {
    glutSwapBuffers();
}

void Canvas::drawPoint(double x, double y, float r, float g, float b, float size) const {
    glColor3f(r, g, b);
    glPointSize(size);
    glBegin(GL_POINTS);
    glVertex2d(x, y);
    glEnd();
    glPointSize(1.0f);
}

void Canvas::drawCircle(
    double cx,
    double cy,
    double radius,
    float r,
    float g,
    float b,
    float lineWidth,
    int segments) const {
    if (radius <= 0.0 || segments < 3) {
        return;
    }

    glColor3f(r, g, b);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double theta = kTwoPi * static_cast<double>(i) / static_cast<double>(segments);
        const double vx = cx + radius * std::cos(theta);
        const double vy = cy + radius * std::sin(theta);
        glVertex2d(vx, vy);
    }
    glEnd();
    glLineWidth(1.0f);
}

void Canvas::drawEllipse(
    double cx,
    double cy,
    double semiMajor,
    double semiMinor,
    double angleRadians,
    float r,
    float g,
    float b,
    float lineWidth,
    int segments) const {
    if (semiMajor <= 0.0 || semiMinor <= 0.0 || segments < 3) {
        return;
    }

    const double cosA = std::cos(angleRadians);
    const double sinA = std::sin(angleRadians);

    glColor3f(r, g, b);
    glLineWidth(lineWidth);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < segments; ++i) {
        const double t = kTwoPi * static_cast<double>(i) / static_cast<double>(segments);
        const double localX = semiMajor * std::cos(t);
        const double localY = semiMinor * std::sin(t);
        const double vx = cx + localX * cosA - localY * sinA;
        const double vy = cy + localX * sinA + localY * cosA;
        glVertex2d(vx, vy);
    }
    glEnd();
    glLineWidth(1.0f);
}

void Canvas::drawText(double x, double y, const std::string& text, float r, float g, float b) const {
    glColor3f(r, g, b);
    glRasterPos2d(x, y);
    for (unsigned char ch : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, ch);
    }
}

void Canvas::onReshape(int width, int height) {
    width_ = std::max(1, width);
    height_ = std::max(1, height);

    glViewport(0, 0, width_, height_);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Top-left (0, 0) matches GLUT mouse coordinates directly.
    gluOrtho2D(0.0, static_cast<double>(width_), static_cast<double>(height_), 0.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Canvas::onMouseButton(int /*button*/, int /*state*/, int /*x*/, int /*y*/) {}

void Canvas::onMouseMotion(int /*x*/, int /*y*/) {}

void Canvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/) {
    if (key == 27) { // ESC
        std::exit(0);
    }
}

void Canvas::displayCallback() {
    if (activeInstance_ != nullptr) {
        activeInstance_->onDisplay();
    }
}

void Canvas::reshapeCallback(int width, int height) {
    if (activeInstance_ != nullptr) {
        activeInstance_->onReshape(width, height);
    }
}

void Canvas::mouseButtonCallback(int button, int state, int x, int y) {
    if (activeInstance_ != nullptr) {
        activeInstance_->onMouseButton(button, state, x, y);
    }
}

void Canvas::mouseMotionCallback(int x, int y) {
    if (activeInstance_ != nullptr) {
        activeInstance_->onMouseMotion(x, y);
    }
}

void Canvas::keyboardCallback(unsigned char key, int x, int y) {
    if (activeInstance_ != nullptr) {
        activeInstance_->onKeyboard(key, x, y);
    }
}

} // namespace articulus
