#include "BestFitCanvas.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <sstream>

namespace
{
    const std::size_t GridPointCount =
        GridGeometry::Dimension * GridGeometry::Dimension;
    const double SelectionRadius = 0.45;
    const char* WindowInstructions =
        "Problem 2 - Best-Fit Circle | Click points | G: fit | C: clear | Esc: quit";
}

BestFitCanvas::BestFitCanvas()
: _gridWidth(0)
, _gridHeight(0)
, _gridReady(false)
, _hasFit(false)
{
    _fitResult.success = false;
    _fitResult.center.x = 0.0;
    _fitResult.center.y = 0.0;
    _fitResult.radius = 0.0;
    _fitResult.failure = CircleFit::InsufficientPoints;
}

BestFitCanvas::~BestFitCanvas()
{
}

void BestFitCanvas::ensureGrid()
{
    if (_gridReady && _gridWidth == _width && _gridHeight == _height) {
        return;
    }

    _gridWidth = _width;
    _gridHeight = _height;
    _gridTransform.Reset(_width, _height);
    _gridReady = true;
}

void BestFitCanvas::drawGrid()
{
    for (std::size_t i = 0; i < GridPointCount; ++i) {
        const GridGeometry::Coordinate logicalPoint = GridGeometry::CoordinateAtIndex(i);
        const GridGeometry::CanvasPosition canvasPoint = _gridTransform.GridToCanvas(logicalPoint);
        drawPoint(static_cast<GLfloat>(canvasPoint.x), static_cast<GLfloat>(canvasPoint.y),
            145, 145, 145, 5.0f);
    }

    for (std::vector<std::size_t>::const_iterator selected = _selectedPoints.begin();
        selected != _selectedPoints.end(); ++selected) {
        const GridGeometry::Coordinate logicalPoint = GridGeometry::CoordinateAtIndex(*selected);
        const GridGeometry::CanvasPosition canvasPoint = _gridTransform.GridToCanvas(logicalPoint);
        drawPoint(static_cast<GLfloat>(canvasPoint.x), static_cast<GLfloat>(canvasPoint.y),
            20, 85, 220, 9.0f);
    }
}

bool BestFitCanvas::findNearestGridPoint(int x, int y, std::size_t& index) const
{
    const GridGeometry::Coordinate click = _gridTransform.CanvasToGrid(x, y);
    double nearestDistanceSquared = SelectionRadius * SelectionRadius;
    bool found = false;

    for (std::size_t i = 0; i < GridPointCount; ++i) {
        const GridGeometry::Coordinate point = GridGeometry::CoordinateAtIndex(i);
        const double dx = point.column - click.column;
        const double dy = point.row - click.row;
        const double distanceSquared = dx * dx + dy * dy;
        if (distanceSquared <= nearestDistanceSquared) {
            nearestDistanceSquared = distanceSquared;
            index = i;
            found = true;
        }
    }
    return found;
}

void BestFitCanvas::updateTitle()
{
    std::ostringstream title;
    title << WindowInstructions << " | ";
    if (!_fitMessage.empty()) {
        title << _fitMessage;
    } else {
        title << "Selected: " << _selectedPoints.size();
    }
    glutSetWindowTitle(title.str().c_str());
}

void BestFitCanvas::calculateFit()
{
    std::vector<CircleFit::Point> points;
    points.reserve(_selectedPoints.size());
    for (std::vector<std::size_t>::const_iterator selected = _selectedPoints.begin();
        selected != _selectedPoints.end(); ++selected) {
        const GridGeometry::Coordinate point = GridGeometry::CoordinateAtIndex(*selected);
        CircleFit::Point fitPoint;
        fitPoint.x = point.column;
        fitPoint.y = point.row;
        points.push_back(fitPoint);
    }

    _fitResult = CircleFit::Fit(points);
    _hasFit = _fitResult.success;
    if (_hasFit) {
        std::ostringstream message;
        message << "Fitted radius: " << _fitResult.radius << " grid units";
        _fitMessage = message.str();
    } else {
        _fitMessage = CircleFit::FailureMessage(_fitResult.failure);
    }
    updateTitle();
}

void BestFitCanvas::display()
{
    ensureGrid();
    clear();
    drawGrid();

    if (_hasFit) {
        GridGeometry::Coordinate center;
        center.column = _fitResult.center.x;
        center.row = _fitResult.center.y;
        const GridGeometry::CanvasPosition canvasCenter = _gridTransform.GridToCanvas(center);
        const double canvasRadius = _fitResult.radius * _gridTransform.GridSpacing();
        drawCircle(static_cast<GLfloat>(canvasCenter.x), static_cast<GLfloat>(canvasCenter.y),
            static_cast<GLfloat>(canvasRadius), 30, 150, 70, 2.5f);
    }

    swapBuffers();
}

void BestFitCanvas::onMouseButton(int button, int state, int x, int y)
{
    ensureGrid();
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) {
        return;
    }

    std::size_t index = 0;
    if (findNearestGridPoint(x, y, index)) {
        std::vector<std::size_t>::iterator selected =
            std::find(_selectedPoints.begin(), _selectedPoints.end(), index);
        if (selected == _selectedPoints.end()) {
            _selectedPoints.push_back(index);
        } else {
            _selectedPoints.erase(selected);
        }
        _hasFit = false;
        _fitMessage.clear();
        updateTitle();
        refresh();
    }
}

void BestFitCanvas::onKeyboard(unsigned char key, int, int)
{
    ensureGrid();
    switch (key) {
    case 27:
        std::exit(0);
        break;
    case 'g':
    case 'G':
        calculateFit();
        break;
    case 'c':
    case 'C':
        _selectedPoints.clear();
        _hasFit = false;
        _fitMessage.clear();
        updateTitle();
        break;
    default:
        break;
    }
    refresh();
}
