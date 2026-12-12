#include "CircleRasterizer.h"
#include "../Common/GeometryUtils.h"
#include <cmath>
#include <algorithm>
#include <limits>

namespace Articulus
{
    RasterizationResult CircleRasterizer::rasterize(
        const std::vector<GridPoint>& gridPoints,
        double centerX,
        double centerY,
        double radius,
        double gridSpacing)
    {
        RasterizationResult result;
        result.centerX = centerX;
        result.centerY = centerY;
        result.radius = radius;

        if (gridPoints.empty() ||
            !GeometryUtils::isFiniteValue(centerX) ||
            !GeometryUtils::isFiniteValue(centerY) ||
            !GeometryUtils::isFiniteValue(radius) ||
            !GeometryUtils::isFiniteValue(gridSpacing) ||
            radius <= GeometryUtils::EPSILON ||
            gridSpacing <= GeometryUtils::EPSILON)
        {
            return result;
        }

        // Adaptive sector count: ~1 sector per 0.85 * gridSpacing along the circumference,
        // clamped to [8, 128] so both small and large circles have balanced angular coverage.
        const double circumference = GeometryUtils::TWO_PI * radius;
        const int rawSectors = static_cast<int>(std::floor(circumference / (0.85 * gridSpacing) + 0.5));
        const int sectorCount = std::max(8, std::min(128, rawSectors));
        const double sectorAngle = GeometryUtils::TWO_PI / static_cast<double>(sectorCount);

        // Radial tolerance = sqrt(2)/2 * gridSpacing (half the diagonal of a grid cell).
        // Any circle passing through a grid cell is at most this distance from a cell vertex.
        const double halfDiagonalFactor = 0.7071067811865475;
        const double radialTolerance = halfDiagonalFactor * gridSpacing;

        std::vector<int> bestIndexPerSector(static_cast<std::size_t>(sectorCount), -1);
        std::vector<double> bestErrorPerSector(static_cast<std::size_t>(sectorCount), radialTolerance);

        for (std::size_t i = 0; i < gridPoints.size(); ++i)
        {
            const double px = gridPoints[i].x;
            const double py = gridPoints[i].y;
            const double dist = GeometryUtils::euclideanDistance(centerX, centerY, px, py);
            const double radialError = std::fabs(dist - radius);

            if (radialError > radialTolerance)
            {
                continue;
            }

            // Skip points at the exact center where angle is undefined.
            if (dist <= GeometryUtils::EPSILON)
            {
                continue;
            }

            const double angle = GeometryUtils::computeAngle(centerX, centerY, px, py);
            int sector = static_cast<int>(std::floor(angle / sectorAngle));
            if (sector >= sectorCount)
            {
                sector = sectorCount - 1;
            }
            if (sector < 0)
            {
                sector = 0;
            }

            const std::size_t sIdx = static_cast<std::size_t>(sector);
            if (bestIndexPerSector[sIdx] == -1 || radialError < bestErrorPerSector[sIdx])
            {
                bestIndexPerSector[sIdx] = static_cast<int>(i);
                bestErrorPerSector[sIdx] = radialError;
            }
        }

        // Deduplicate selected indices while preserving order.
        std::vector<bool> alreadySelected(gridPoints.size(), false);
        for (int s = 0; s < sectorCount; ++s)
        {
            const int ptIdx = bestIndexPerSector[static_cast<std::size_t>(s)];
            if (ptIdx >= 0 && !alreadySelected[static_cast<std::size_t>(ptIdx)])
            {
                alreadySelected[static_cast<std::size_t>(ptIdx)] = true;
                result.selectedIndices.push_back(ptIdx);
            }
        }

        if (result.selectedIndices.empty())
        {
            return result;
        }

        // Compute concentric inner and outer bounding radii from the selected points.
        double minDist = std::numeric_limits<double>::max();
        double maxDist = 0.0;

        for (std::size_t i = 0; i < result.selectedIndices.size(); ++i)
        {
            const GridPoint& pt = gridPoints[static_cast<std::size_t>(result.selectedIndices[i])];
            const double d = GeometryUtils::euclideanDistance(centerX, centerY, pt.x, pt.y);
            if (d < minDist)
            {
                minDist = d;
            }
            if (d > maxDist)
            {
                maxDist = d;
            }
        }

        if (GeometryUtils::isFiniteValue(minDist) && GeometryUtils::isFiniteValue(maxDist))
        {
            result.innerRadius = minDist;
            result.outerRadius = maxDist;
            result.isValid = true;
        }

        return result;
    }
}
