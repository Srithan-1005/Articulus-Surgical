#ifndef CIRCLE_RASTERIZER_H
#define CIRCLE_RASTERIZER_H

#include "../Common/GridPoint.h"
#include <vector>

namespace Articulus
{
    struct RasterizationResult
    {
        bool isValid;
        double centerX;
        double centerY;
        double radius;
        double innerRadius;
        double outerRadius;
        std::vector<int> selectedIndices;

        RasterizationResult()
            : isValid(false)
            , centerX(0.0)
            , centerY(0.0)
            , radius(0.0)
            , innerRadius(0.0)
            , outerRadius(0.0)
        {
        }
    };

    //! Identifies representative grid points along a user-defined circle circumference
    //! using an adaptive angular-sector nearest-neighbor strategy, and computes
    //! concentric inner and outer bounding radii.
    class CircleRasterizer
    {
    public:
        static RasterizationResult rasterize(
            const std::vector<GridPoint>& gridPoints,
            double centerX,
            double centerY,
            double radius,
            double gridSpacing);
    };
}

#endif // CIRCLE_RASTERIZER_H
