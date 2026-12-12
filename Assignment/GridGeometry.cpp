#include "GridGeometry.h"

#include <algorithm>

namespace GridGeometry
{
    Coordinate CoordinateAtIndex(std::size_t index)
    {
        Coordinate coordinate;
        coordinate.column = static_cast<double>(index % Dimension);
        coordinate.row = static_cast<double>(index / Dimension);
        return coordinate;
    }

    Transform::Transform()
    : _left(0.0)
    , _top(0.0)
    , _spacing(1.0)
    {
    }

    void Transform::Reset(unsigned int canvasWidth, unsigned int canvasHeight)
    {
        const double shorterSide = static_cast<double>((std::min)(canvasWidth, canvasHeight));
        const double gridSpan = shorterSide * 0.91;
        _spacing = gridSpan / (Dimension - 1);
        if (_spacing <= 0.0) {
            _spacing = 1.0;
        }

        const double actualSpan = _spacing * (Dimension - 1);
        _left = (canvasWidth - actualSpan) / 2.0;
        _top = (canvasHeight - actualSpan) / 2.0;
    }

    Coordinate Transform::CanvasToGrid(double x, double y) const
    {
        Coordinate coordinate;
        coordinate.column = (x - _left) / _spacing;
        coordinate.row = (y - _top) / _spacing;
        return coordinate;
    }

    CanvasPosition Transform::GridToCanvas(Coordinate coordinate) const
    {
        CanvasPosition position;
        position.x = _left + coordinate.column * _spacing;
        position.y = _top + coordinate.row * _spacing;
        return position;
    }

    double Transform::GridSpacing() const
    {
        return _spacing;
    }
}
