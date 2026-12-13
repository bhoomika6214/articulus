/**
 * @file glut.h
 * @brief Compatibility wrapper for GLUT / FreeGLUT headers across MSVC and MinGW.
 */
#ifndef ARTICULUS_COMMON_GLUT_H
#define ARTICULUS_COMMON_GLUT_H

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#if defined(__has_include)
#  if __has_include(<GL/freeglut.h>)
#    include <GL/freeglut.h>
#  elif __has_include(<GL/glut.h>)
#    include <GL/glut.h>
#  else
#    include "GL/glut.h"
#  endif
#else
#  include <GL/freeglut.h>
#endif

#endif // ARTICULUS_COMMON_GLUT_H
