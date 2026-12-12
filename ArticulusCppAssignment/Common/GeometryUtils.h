#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

namespace Articulus
{
    namespace GeometryUtils
    {
        static const double PI = 3.14159265358979323846;
        static const double TWO_PI = 2.0 * PI;
        static const double EPSILON = 1e-9;

        //! Returns true if value is finite (neither NaN nor +/-infinity).
        bool isFiniteValue(double value);

        //! Returns squared Euclidean distance between two 2D points.
        double squaredDistance(double x1, double y1, double x2, double y2);

        //! Returns Euclidean distance between two 2D points.
        double euclideanDistance(double x1, double y1, double x2, double y2);

        //! Returns angle in radians in [0, 2*PI) from (cx, cy) to (px, py).
        double computeAngle(double cx, double cy, double px, double py);

        //! Normalizes an angle in radians to [0, 2*PI).
        double normalizeAngle(double angle);

        //! Clamps value to [minVal, maxVal].
        double clamp(double value, double minVal, double maxVal);
    }
}

#endif // GEOMETRY_UTILS_H
