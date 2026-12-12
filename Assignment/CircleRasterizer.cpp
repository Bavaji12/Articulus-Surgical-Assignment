#include "CircleRasterizer.h"

#include <climits>
#include <set>
#include <utility>

namespace
{
    void AddPoint(std::set<std::pair<int, int> >& points, long long column, long long row)
    {
        if (column < INT_MIN || column > INT_MAX || row < INT_MIN || row > INT_MAX) {
            return;
        }
        points.insert(std::make_pair(static_cast<int>(column), static_cast<int>(row)));
    }
}

namespace CircleRasterizer
{
    std::vector<Point> MidpointCircle(int centerColumn, int centerRow, int radius)
    {
        std::vector<Point> result;
        if (radius < 0) {
            return result;
        }

        std::set<std::pair<int, int> > uniquePoints;
        long long x = 0;
        long long y = radius;
        long long decision = 1 - y;

        while (x <= y) {
            AddPoint(uniquePoints, centerColumn + x, centerRow + y);
            AddPoint(uniquePoints, centerColumn + y, centerRow + x);
            AddPoint(uniquePoints, centerColumn - y, centerRow + x);
            AddPoint(uniquePoints, centerColumn - x, centerRow + y);
            AddPoint(uniquePoints, centerColumn - x, centerRow - y);
            AddPoint(uniquePoints, centerColumn - y, centerRow - x);
            AddPoint(uniquePoints, centerColumn + y, centerRow - x);
            AddPoint(uniquePoints, centerColumn + x, centerRow - y);

            ++x;
            if (decision < 0) {
                decision += 2 * x + 1;
            } else {
                --y;
                decision += 2 * (x - y) + 1;
            }
        }

        result.reserve(uniquePoints.size());
        for (std::set<std::pair<int, int> >::const_iterator point = uniquePoints.begin();
            point != uniquePoints.end(); ++point) {
            Point rasterPoint;
            rasterPoint.column = point->first;
            rasterPoint.row = point->second;
            result.push_back(rasterPoint);
        }
        return result;
    }
}
