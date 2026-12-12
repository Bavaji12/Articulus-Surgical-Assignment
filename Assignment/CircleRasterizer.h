#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include <vector>

namespace CircleRasterizer
{
    struct Point
    {
        int column;
        int row;
    };

    std::vector<Point> MidpointCircle(int centerColumn, int centerRow, int radius);
}

#endif
