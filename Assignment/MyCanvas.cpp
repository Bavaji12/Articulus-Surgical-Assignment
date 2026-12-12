#include "MyCanvas.h"
#include "CircleRasterizer.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <sstream>

namespace
{
    const double Pi = 3.14159265358979323846;
    const std::size_t GridPointCount =
        GridGeometry::Dimension * GridGeometry::Dimension;
}

MyCanvas::MyCanvas()
: _gridWidth(0)
, _gridHeight(0)
, _gridReady(false)
, _dragging(false)
, _hasCircle(false)
, _circleCenterCanvasX(0.0)
, _circleCenterCanvasY(0.0)
, _circleRadiusGrid(0.0)
, _circleRadiusCanvas(0.0)
, _circleCanvasWidth(0)
, _circleCanvasHeight(0)
, _innerRadius(0.0)
, _outerRadius(0.0)
{
    _circleCenterGrid.column = 0.0;
    _circleCenterGrid.row = 0.0;
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::ensureGrid()
{
    if (_gridReady && _gridWidth == _width && _gridHeight == _height) {
        return;
    }

    _gridWidth = _width;
    _gridHeight = _height;
    _gridTransform.Reset(_width, _height);
    _gridReady = true;

    if (_hasCircle) {
        const GridGeometry::CanvasPosition center = _gridTransform.GridToCanvas(_circleCenterGrid);
        _circleCenterCanvasX = center.x;
        _circleCenterCanvasY = center.y;
        _circleRadiusCanvas = _circleRadiusGrid * _gridTransform.GridSpacing();
        _circleCanvasWidth = _width;
        _circleCanvasHeight = _height;
    }
}

void MyCanvas::drawGrid()
{
    for (std::size_t i = 0; i < GridPointCount; ++i) {
        const GridGeometry::Coordinate logicalPoint = GridGeometry::CoordinateAtIndex(i);
        const GridGeometry::CanvasPosition canvasPoint = _gridTransform.GridToCanvas(logicalPoint);
        drawPoint(static_cast<GLfloat>(canvasPoint.x), static_cast<GLfloat>(canvasPoint.y),
            145, 145, 145, 5.0f);
    }
}

void MyCanvas::resetRasterization()
{
    _hasCircle = false;
    _circumferencePoints.clear();
    _circleRadiusGrid = 0.0;
    _circleRadiusCanvas = 0.0;
    _innerRadius = 0.0;
    _outerRadius = 0.0;
    _rasterizationMessage.clear();
}

void MyCanvas::updateRasterization()
{
    _circumferencePoints.clear();
    _innerRadius = 0.0;
    _outerRadius = 0.0;
    if (!_hasCircle) {
        return;
    }

    const double roundedColumn = std::floor(_circleCenterGrid.column + 0.5);
    const double roundedRow = std::floor(_circleCenterGrid.row + 0.5);
    const double roundedRadius = std::floor(_circleRadiusGrid + 0.5);
    const bool integerCircle =
        std::fabs(_circleCenterGrid.column - roundedColumn) <= 1.0e-9 &&
        std::fabs(_circleCenterGrid.row - roundedRow) <= 1.0e-9 &&
        std::fabs(_circleRadiusGrid - roundedRadius) <= 1.0e-9 &&
        roundedColumn >= 0.0 && roundedColumn < GridGeometry::Dimension &&
        roundedRow >= 0.0 && roundedRow < GridGeometry::Dimension &&
        roundedRadius <= (std::numeric_limits<int>::max)();

    if (integerCircle) {
        const std::vector<CircleRasterizer::Point> rasterPoints =
            CircleRasterizer::MidpointCircle(static_cast<int>(roundedColumn),
                static_cast<int>(roundedRow), static_cast<int>(roundedRadius));
        for (std::vector<CircleRasterizer::Point>::const_iterator point = rasterPoints.begin();
            point != rasterPoints.end(); ++point) {
            if (point->column >= 0 && point->column < GridGeometry::Dimension &&
                point->row >= 0 && point->row < GridGeometry::Dimension) {
                _circumferencePoints.push_back(
                    static_cast<std::size_t>(point->row * GridGeometry::Dimension + point->column));
            }
        }
    }

    if (_circumferencePoints.empty()) {
        const double circumference = 2.0 * Pi * _circleRadiusGrid;
        int sectorCount = static_cast<int>(std::ceil(circumference / 1.25));
        sectorCount = (std::max)(12, (std::min)(720, sectorCount));
        const double tolerance = 0.75;
        std::vector<std::size_t> bestPoint(sectorCount, GridPointCount);
        std::vector<double> bestError(sectorCount, (std::numeric_limits<double>::max)());

        for (std::size_t i = 0; i < GridPointCount; ++i) {
            const GridGeometry::Coordinate point = GridGeometry::CoordinateAtIndex(i);
            const double dx = point.column - _circleCenterGrid.column;
            const double dy = point.row - _circleCenterGrid.row;
            const double distance = std::sqrt(dx * dx + dy * dy);
            const double error = std::fabs(distance - _circleRadiusGrid);
            double angle = std::atan2(dy, dx);
            if (angle < 0.0) {
                angle += 2.0 * Pi;
            }
            int sector = static_cast<int>(angle * sectorCount / (2.0 * Pi));
            sector = (std::min)(sector, sectorCount - 1);
            if (error <= tolerance && error < bestError[sector]) {
                bestError[sector] = error;
                bestPoint[sector] = i;
            }
        }

        for (int sector = 0; sector < sectorCount; ++sector) {
            if (bestPoint[sector] != GridPointCount) {
                _circumferencePoints.push_back(bestPoint[sector]);
            }
        }
    }

    if (_circumferencePoints.empty()) {
        std::size_t nearest = 0;
        double nearestError = (std::numeric_limits<double>::max)();
        for (std::size_t i = 0; i < GridPointCount; ++i) {
            const GridGeometry::Coordinate point = GridGeometry::CoordinateAtIndex(i);
            const double dx = point.column - _circleCenterGrid.column;
            const double dy = point.row - _circleCenterGrid.row;
            const double error = std::fabs(std::sqrt(dx * dx + dy * dy) - _circleRadiusGrid);
            if (error < nearestError) {
                nearestError = error;
                nearest = i;
            }
        }
        _circumferencePoints.push_back(nearest);
    }

    _innerRadius = (std::numeric_limits<double>::max)();
    for (std::vector<std::size_t>::const_iterator selected = _circumferencePoints.begin();
        selected != _circumferencePoints.end(); ++selected) {
        const GridGeometry::Coordinate point = GridGeometry::CoordinateAtIndex(*selected);
        const double dx = point.column - _circleCenterGrid.column;
        const double dy = point.row - _circleCenterGrid.row;
        const double distance = std::sqrt(dx * dx + dy * dy);
        _innerRadius = (std::min)(_innerRadius, distance);
        _outerRadius = (std::max)(_outerRadius, distance);
    }

    std::ostringstream message;
    message << "Problem 1 - Circle Rasterization | Grid points: " << _circumferencePoints.size()
        << " | left-drag to draw | Esc quits";
    _rasterizationMessage = message.str();
    glutSetWindowTitle(_rasterizationMessage.c_str());
}

void MyCanvas::display()
{
    ensureGrid();
    clear();
    drawGrid();

    if (!_dragging) {
        for (std::vector<std::size_t>::const_iterator selected = _circumferencePoints.begin();
            selected != _circumferencePoints.end(); ++selected) {
            const GridGeometry::Coordinate logicalPoint = GridGeometry::CoordinateAtIndex(*selected);
            const GridGeometry::CanvasPosition canvasPoint = _gridTransform.GridToCanvas(logicalPoint);
            drawPoint(static_cast<GLfloat>(canvasPoint.x), static_cast<GLfloat>(canvasPoint.y),
                20, 85, 220, 9.0f);
        }
    }

    if (_hasCircle) {
        double centerX = _circleCenterCanvasX;
        double centerY = _circleCenterCanvasY;
        double originalRadius = _circleRadiusCanvas;
        if (_circleCanvasWidth != _width || _circleCanvasHeight != _height) {
            const GridGeometry::CanvasPosition center = _gridTransform.GridToCanvas(_circleCenterGrid);
            centerX = center.x;
            centerY = center.y;
            originalRadius = _circleRadiusGrid * _gridTransform.GridSpacing();
        }

        const double spacing = _gridTransform.GridSpacing();
        drawCircle(static_cast<GLfloat>(centerX), static_cast<GLfloat>(centerY),
            static_cast<GLfloat>(originalRadius), 20, 85, 220, 3.0f);
        if (!_dragging) {
            drawCircle(static_cast<GLfloat>(centerX), static_cast<GLfloat>(centerY),
                static_cast<GLfloat>(_innerRadius * spacing), 220, 45, 45, 1.2f);
            drawCircle(static_cast<GLfloat>(centerX), static_cast<GLfloat>(centerY),
                static_cast<GLfloat>(_outerRadius * spacing), 220, 45, 45, 1.2f);
        }
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    ensureGrid();
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    if (state == GLUT_DOWN) {
        resetRasterization();
        _circleCenterCanvasX = x;
        _circleCenterCanvasY = y;
        _circleCenterGrid = _gridTransform.CanvasToGrid(x, y);
        _circleRadiusGrid = 0.0;
        _circleRadiusCanvas = 0.0;
        _circleCanvasWidth = _width;
        _circleCanvasHeight = _height;
        _hasCircle = true;
        _dragging = true;
    } else if (state == GLUT_UP && _dragging) {
        const GridGeometry::Coordinate currentGrid = _gridTransform.CanvasToGrid(x, y);
        const double gridDx = currentGrid.column - _circleCenterGrid.column;
        const double gridDy = currentGrid.row - _circleCenterGrid.row;
        const double canvasDx = x - _circleCenterCanvasX;
        const double canvasDy = y - _circleCenterCanvasY;
        _circleRadiusGrid = std::sqrt(gridDx * gridDx + gridDy * gridDy);
        _circleRadiusCanvas = std::sqrt(canvasDx * canvasDx + canvasDy * canvasDy);
        _dragging = false;
        updateRasterization();
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    ensureGrid();
    if (!_dragging) {
        return;
    }

    const GridGeometry::Coordinate currentGrid = _gridTransform.CanvasToGrid(x, y);
    const double gridDx = currentGrid.column - _circleCenterGrid.column;
    const double gridDy = currentGrid.row - _circleCenterGrid.row;
    const double canvasDx = x - _circleCenterCanvasX;
    const double canvasDy = y - _circleCenterCanvasY;
    _circleRadiusGrid = std::sqrt(gridDx * gridDx + gridDy * gridDy);
    _circleRadiusCanvas = std::sqrt(canvasDx * canvasDx + canvasDy * canvasDy);
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    switch (key) {
    case 27:
        std::exit(0);
        break;
    case 'c':
    case 'C':
        _dragging = false;
        resetRasterization();
        glutSetWindowTitle("Problem 1 - Circle Rasterization | Left-drag to draw | Esc quits");
        break;
    default:
        break;
    }
    refresh();
}
