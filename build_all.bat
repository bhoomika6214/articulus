@echo off
setlocal

set ROOT=%~dp0
set ROOT=%ROOT:~0,-1%
set INC=%ROOT%\Dependencies\freeglut\include
set LIBDIR=%ROOT%\Dependencies\freeglut\lib
set FLAGS=-std=c++17 -O2 -Wall -Wextra -DFREEGLUT_STATIC -I"%INC%"
set LIBS=-L"%LIBDIR%" -lfreeglut_static -lopengl32 -lglu32 -lwinmm -lgdi32 -static-libgcc -static-libstdc++ -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
set COMMON="%ROOT%\Common\Canvas.cpp" "%ROOT%\Common\CoordinateMapper.cpp" "%ROOT%\Common\GeometryUtils.cpp" "%ROOT%\Common\GridModel.cpp"

if not exist "%ROOT%\bin" mkdir "%ROOT%\bin"

echo [1/4] Building Problem 1: Circle Rasterization...
g++ %FLAGS% %COMMON% "%ROOT%\Problem1_CircleRasterization\CircleRasterizer.cpp" "%ROOT%\Problem1_CircleRasterization\MyCanvas.cpp" "%ROOT%\Problem1_CircleRasterization\main.cpp" -o "%ROOT%\bin\Problem1_CircleRasterization.exe" %LIBS%
if errorlevel 1 exit /b 1

echo [2/4] Building Problem 2: Best-Fit Circle...
g++ %FLAGS% %COMMON% "%ROOT%\Problem2_BestFitCircle\CircleFitter.cpp" "%ROOT%\Problem2_BestFitCircle\MyCanvas.cpp" "%ROOT%\Problem2_BestFitCircle\main.cpp" -o "%ROOT%\bin\Problem2_BestFitCircle.exe" %LIBS%
if errorlevel 1 exit /b 1

echo [3/4] Building Extra Credit: Best-Fit Ellipse...
g++ %FLAGS% %COMMON% "%ROOT%\Extra_Credit\EllipseFitter.cpp" "%ROOT%\Extra_Credit\MyCanvas.cpp" "%ROOT%\Extra_Credit\main.cpp" -o "%ROOT%\bin\Extra_Credit.exe" %LIBS%
if errorlevel 1 exit /b 1

echo [4/4] Building Automated Test Suite...
g++ -std=c++17 -O2 -Wall -Wextra -static-libgcc -static-libstdc++ -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic "%ROOT%\Common\CoordinateMapper.cpp" "%ROOT%\Common\GeometryUtils.cpp" "%ROOT%\Common\GridModel.cpp" "%ROOT%\Problem1_CircleRasterization\CircleRasterizer.cpp" "%ROOT%\Problem2_BestFitCircle\CircleFitter.cpp" "%ROOT%\Extra_Credit\EllipseFitter.cpp" "%ROOT%\Tests\test_suite.cpp" -o "%ROOT%\bin\test_suite.exe"
if errorlevel 1 exit /b 1

echo.
echo Build succeeded! Binaries written to "%ROOT%\bin\"
echo Running test suite...
"%ROOT%\bin\test_suite.exe"
