#ifndef GridGeometry_h
#define GridGeometry_h

#include <cstddef>

namespace GridGeometry
{
    const int Dimension = 20;

    struct Coordinate
    {
        double column;
        double row;
    };

    struct CanvasPosition
    {
        double x;
        double y;
    };

    Coordinate CoordinateAtIndex(std::size_t index);

    class Transform
    {
    public:
        Transform();
        void Reset(unsigned int canvasWidth, unsigned int canvasHeight);
        Coordinate CanvasToGrid(double x, double y) const;
        CanvasPosition GridToCanvas(Coordinate coordinate) const;
        double GridSpacing() const;

    private:
        double _left;
        double _top;
        double _spacing;
    };
}

#endif
