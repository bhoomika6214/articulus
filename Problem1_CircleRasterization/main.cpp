/**
 * @file main.cpp
 * @brief Entry point for Articulus Assignment - Problem 1 (Circle Rasterization).
 */
#include "MyCanvas.h"

int main(int argc, char** argv) {
    articulus::MyCanvas canvas(760, 780);
    canvas.init(argc, argv);
    canvas.run();
    return 0;
}
