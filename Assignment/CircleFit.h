#ifndef CircleFit_h
#define CircleFit_h

#include <vector>

namespace CircleFit
{
    struct Point
    {
        double x;
        double y;
    };

    enum Failure
    {
        NoFailure,
        InsufficientPoints,
        CollinearPoints,
        InvalidRadius,
        NonFiniteInput
    };

    struct Result
    {
        bool success;
        Point center;
        double radius;
        Failure failure;
    };

    Result Fit(const std::vector<Point>& points);
    const char* FailureMessage(Failure failure);
}

#endif
