#include "GeometryUtils.h"
#include <cmath>
#include <float.h>

namespace Articulus
{
    namespace GeometryUtils
    {
        bool isFiniteValue(double value)
        {
#ifdef _MSC_VER
            return _finite(value) != 0;
#else
            return std::isfinite(value);
#endif
        }

        double squaredDistance(double x1, double y1, double x2, double y2)
        {
            const double dx = x2 - x1;
            const double dy = y2 - y1;
            return dx * dx + dy * dy;
        }

        double euclideanDistance(double x1, double y1, double x2, double y2)
        {
            return std::sqrt(squaredDistance(x1, y1, x2, y2));
        }

        double computeAngle(double cx, double cy, double px, double py)
        {
            return normalizeAngle(std::atan2(py - cy, px - cx));
        }

        double normalizeAngle(double angle)
        {
            double result = std::fmod(angle, TWO_PI);
            if (result < 0.0)
            {
                result += TWO_PI;
            }
            return result;
        }

        double clamp(double value, double minVal, double maxVal)
        {
            if (value < minVal)
            {
                return minVal;
            }
            if (value > maxVal)
            {
                return maxVal;
            }
            return value;
        }
    }
}
