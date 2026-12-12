
#include "CircleFit.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace
{
    bool IsFinite(double value)
    {
        return value == value &&
            value <= (std::numeric_limits<double>::max)() &&
            value >= -(std::numeric_limits<double>::max)();
    }

    bool Solve3By3(double matrix[3][4], double solution[3])
    {
        double matrixScale = 0.0;

        for (int row = 0; row < 3; ++row) {
            for (int column = 0; column < 3; ++column) {
                const double value = std::fabs(matrix[row][column]);
                if (value > matrixScale) {
                    matrixScale = value;
                }
            }
        }

        if (matrixScale == 0.0 || !IsFinite(matrixScale)) {
            return false;
        }

        const double pivotTolerance = matrixScale * 1.0e-10;

        for (int column = 0; column < 3; ++column) {
            int pivotRow = column;

            for (int row = column + 1; row < 3; ++row) {
                if (std::fabs(matrix[row][column]) >
                    std::fabs(matrix[pivotRow][column])) {
                    pivotRow = row;
                }
            }

            if (std::fabs(matrix[pivotRow][column]) <= pivotTolerance) {
                return false;
            }

            if (pivotRow != column) {
                for (int entry = column; entry < 4; ++entry) {
                    const double temporary = matrix[column][entry];
                    matrix[column][entry] = matrix[pivotRow][entry];
                    matrix[pivotRow][entry] = temporary;
                }
            }

            for (int row = column + 1; row < 3; ++row) {
                const double factor =
                    matrix[row][column] / matrix[column][column];

                for (int entry = column; entry < 4; ++entry) {
                    matrix[row][entry] -= factor * matrix[column][entry];
                }
            }
        }

        for (int row = 2; row >= 0; --row) {
            double value = matrix[row][3];

            for (int column = row + 1; column < 3; ++column) {
                value -= matrix[row][column] * solution[column];
            }

            if (std::fabs(matrix[row][row]) <= pivotTolerance) {
                return false;
            }

            solution[row] = value / matrix[row][row];

            if (!IsFinite(solution[row])) {
                return false;
            }
        }

        return true;
    }

    CircleFit::Result MakeFailure(CircleFit::Failure reason)
    {
        CircleFit::Result result = {};
        result.success = false;
        result.failure = reason;
        return result;
    }
}

namespace CircleFit
{
    Result Fit(const std::vector<Point>& points)
    {
        if (points.size() < 3) {
            return MakeFailure(InsufficientPoints);
        }

        std::vector<Point> uniquePoints;
        uniquePoints.reserve(points.size());

        for (std::vector<Point>::const_iterator point = points.begin();
            point != points.end(); ++point) {

            if (!IsFinite(point->x) || !IsFinite(point->y)) {
                return MakeFailure(NonFiniteInput);
            }

            bool duplicate = false;

            for (std::vector<Point>::const_iterator existing = uniquePoints.begin();
                existing != uniquePoints.end(); ++existing) {

                if (std::fabs(existing->x - point->x) <= 1.0e-9 &&
                    std::fabs(existing->y - point->y) <= 1.0e-9) {
                    duplicate = true;
                    break;
                }
            }

            if (!duplicate) {
                uniquePoints.push_back(*point);
            }
        }

        if (uniquePoints.size() < 3) {
            return MakeFailure(InsufficientPoints);
        }

        double meanX = 0.0;
        double meanY = 0.0;

        for (std::vector<Point>::const_iterator point = uniquePoints.begin();
            point != uniquePoints.end(); ++point) {
            meanX += point->x;
            meanY += point->y;
        }

        meanX /= uniquePoints.size();
        meanY /= uniquePoints.size();

        double coordinateScale = 0.0;

        for (std::vector<Point>::const_iterator point = uniquePoints.begin();
            point != uniquePoints.end(); ++point) {

            const double deviation =
                (std::max)(std::fabs(point->x - meanX),
                           std::fabs(point->y - meanY));

            if (deviation > coordinateScale) {
                coordinateScale = deviation;
            }
        }

        if (coordinateScale <= 1.0e-12 || !IsFinite(coordinateScale)) {
            return MakeFailure(InsufficientPoints);
        }

        double normal[3][4] = {};

        for (std::vector<Point>::const_iterator point = uniquePoints.begin();
            point != uniquePoints.end(); ++point) {

            const double x = (point->x - meanX) / coordinateScale;
            const double y = (point->y - meanY) / coordinateScale;
            const double squaredDistance = x * x + y * y;

            const double row[3] = { x, y, 1.0 };
            const double target = -squaredDistance;

            for (int rowIndex = 0; rowIndex < 3; ++rowIndex) {
                for (int columnIndex = 0; columnIndex < 3; ++columnIndex) {
                    normal[rowIndex][columnIndex] +=
                        row[rowIndex] * row[columnIndex];
                }

                normal[rowIndex][3] += row[rowIndex] * target;
            }
        }

        double coefficients[3] = {};

        if (!Solve3By3(normal, coefficients)) {
            return MakeFailure(CollinearPoints);
        }

        const double normalizedCenterX = -coefficients[0] / 2.0;
        const double normalizedCenterY = -coefficients[1] / 2.0;

        double radiusSquared =
            (coefficients[0] * coefficients[0] +
             coefficients[1] * coefficients[1]) / 4.0 - coefficients[2];

        if (!IsFinite(normalizedCenterX) ||
            !IsFinite(normalizedCenterY) ||
            !IsFinite(radiusSquared)) {
            return MakeFailure(InvalidRadius);
        }

        const double radiusTolerance = 1.0e-12 *
            (1.0 + (coefficients[0] * coefficients[0] +
            coefficients[1] * coefficients[1]) / 4.0 +
            std::fabs(coefficients[2]));

        if (radiusSquared < -radiusTolerance) {
            return MakeFailure(InvalidRadius);
        }

        if (radiusSquared < 0.0) {
            radiusSquared = 0.0;
        }

        Result result = {};

        result.success = true;
        result.center.x =
            meanX + normalizedCenterX * coordinateScale;
        result.center.y =
            meanY + normalizedCenterY * coordinateScale;
        result.radius = std::sqrt(radiusSquared) * coordinateScale;
        result.failure = NoFailure;

        if (!IsFinite(result.center.x) ||
            !IsFinite(result.center.y) ||
            !IsFinite(result.radius) ||
            result.radius <= 1.0e-6) {
            return MakeFailure(InvalidRadius);
        }

        return result;
    }

    const char* FailureMessage(Failure failure)
    {
        switch (failure) {
        case InsufficientPoints:
            return "Select at least three distinct points.";

        case CollinearPoints:
            return "Points are collinear or too close to collinear.";

        case InvalidRadius:
            return "The selected points do not produce a valid circle.";

        case NonFiniteInput:
            return "A selected point has invalid coordinates.";

        default:
            return "Circle fitting failed.";
        }
    }
}
