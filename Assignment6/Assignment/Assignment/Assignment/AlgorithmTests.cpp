#include "CircleFit.h"
#include "CircleRasterizer.h"
#include "GridGeometry.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <set>
#include <utility>
#include <vector>

namespace
{
    bool Check(const char* name, bool passed)
    {
        std::cout << (passed ? "PASS: " : "FAIL: ") << name << std::endl;
        return passed;
    }

    CircleFit::Point Point(double x, double y)
    {
        CircleFit::Point point;
        point.x = x;
        point.y = y;
        return point;
    }
}

int main()
{
    int failures = 0;

    const std::vector<CircleRasterizer::Point> midpoint =
        CircleRasterizer::MidpointCircle(10, 10, 5);
    std::set<std::pair<int, int> > uniqueMidpointPoints;
    for (std::vector<CircleRasterizer::Point>::const_iterator point = midpoint.begin();
        point != midpoint.end(); ++point) {
        uniqueMidpointPoints.insert(std::make_pair(point->column, point->row));
    }
    failures += !Check("midpoint circle radius 5 has 28 unique points",
        midpoint.size() == 28 && uniqueMidpointPoints.size() == midpoint.size());

    const std::vector<CircleRasterizer::Point> zeroRadius =
        CircleRasterizer::MidpointCircle(4, 7, 0);
    failures += !Check("midpoint circle radius 0 has one point",
        zeroRadius.size() == 1 && zeroRadius[0].column == 4 && zeroRadius[0].row == 7);

    const std::vector<CircleRasterizer::Point> invalidRadius =
        CircleRasterizer::MidpointCircle(4, 7, -1);
    failures += !Check("negative midpoint radius is rejected", invalidRadius.empty());

    std::vector<CircleFit::Point> sample;
    sample.push_back(Point(15, 10));
    sample.push_back(Point(14, 13));
    sample.push_back(Point(10, 15));
    sample.push_back(Point(7, 14));
    sample.push_back(Point(5, 10));
    sample.push_back(Point(7, 6));
    sample.push_back(Point(10, 5));
    CircleFit::Result fit = CircleFit::Fit(sample);
    failures += !Check("circle-fit regression center (10,10), radius 5",
        fit.success && std::fabs(fit.center.x - 10.0) < 1.0e-8 &&
        std::fabs(fit.center.y - 10.0) < 1.0e-8 &&
        std::fabs(fit.radius - 5.0) < 1.0e-8);

    std::vector<CircleFit::Point> insufficient;
    insufficient.push_back(Point(0, 0));
    insufficient.push_back(Point(1, 0));
    fit = CircleFit::Fit(insufficient);
    failures += !Check("insufficient circle-fit points are rejected",
        !fit.success && fit.failure == CircleFit::InsufficientPoints);

    std::vector<CircleFit::Point> collinear;
    collinear.push_back(Point(0, 0));
    collinear.push_back(Point(1, 1));
    collinear.push_back(Point(2, 2));
    fit = CircleFit::Fit(collinear);
    failures += !Check("collinear circle-fit points are rejected",
        !fit.success && fit.failure == CircleFit::CollinearPoints);

    std::vector<CircleFit::Point> repeated;
    repeated.push_back(Point(1, 0));
    repeated.push_back(Point(1, 0));
    repeated.push_back(Point(0, 1));
    repeated.push_back(Point(1, 1));
    fit = CircleFit::Fit(repeated);
    failures += !Check("duplicate points do not invalidate a valid fit", fit.success);

    std::vector<CircleFit::Point> nonFinite;
    nonFinite.push_back(Point(0, 0));
    nonFinite.push_back(Point(1, 0));
    nonFinite.push_back(Point(std::numeric_limits<double>::quiet_NaN(), 1));
    fit = CircleFit::Fit(nonFinite);
    failures += !Check("non-finite circle-fit input is rejected",
        !fit.success && fit.failure == CircleFit::NonFiniteInput);

    GridGeometry::Transform transform;
    transform.Reset(512, 512);
    GridGeometry::Coordinate logical;
    logical.column = 8.25;
    logical.row = 13.5;
    GridGeometry::CanvasPosition canvas = transform.GridToCanvas(logical);
    GridGeometry::Coordinate roundTrip = transform.CanvasToGrid(canvas.x, canvas.y);
    failures += !Check("grid/canvas coordinate conversion round-trips",
        std::fabs(roundTrip.column - logical.column) < 1.0e-12 &&
        std::fabs(roundTrip.row - logical.row) < 1.0e-12);

    transform.Reset(800, 600);
    canvas = transform.GridToCanvas(logical);
    roundTrip = transform.CanvasToGrid(canvas.x, canvas.y);
    failures += !Check("grid transform remains valid after resize",
        std::fabs(roundTrip.column - logical.column) < 1.0e-12 &&
        std::fabs(roundTrip.row - logical.row) < 1.0e-12);

    if (failures == 0) {
        std::cout << "All tests passed." << std::endl;
    } else {
        std::cout << "Test failures: " << failures << std::endl;
    }
    return failures == 0 ? 0 : 1;
}
