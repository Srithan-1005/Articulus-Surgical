#include "CircleFitter.h"
#include "../Common/GeometryUtils.h"
#include <cmath>
#include <algorithm>

namespace Articulus
{
    bool CircleFitter::solveLinearSystem3x3(double A[3][3], double b[3], double x[3])
    {
        // Compute a scale reference for relative singularity detection.
        double maxEntry = 0.0;
        for (int r = 0; r < 3; ++r)
        {
            for (int c = 0; c < 3; ++c)
            {
                maxEntry = std::max(maxEntry, std::fabs(A[r][c]));
            }
        }

        if (maxEntry <= GeometryUtils::EPSILON)
        {
            return false;
        }

        const double pivotTolerance = 1e-10 * maxEntry;

        // Forward elimination with partial pivoting
        for (int col = 0; col < 3; ++col)
        {
            int pivotRow = col;
            double maxPivot = std::fabs(A[col][col]);
            for (int row = col + 1; row < 3; ++row)
            {
                const double val = std::fabs(A[row][col]);
                if (val > maxPivot)
                {
                    maxPivot = val;
                    pivotRow = row;
                }
            }

            if (maxPivot <= pivotTolerance || !GeometryUtils::isFiniteValue(maxPivot))
            {
                return false;
            }

            if (pivotRow != col)
            {
                for (int c = col; c < 3; ++c)
                {
                    std::swap(A[col][c], A[pivotRow][c]);
                }
                std::swap(b[col], b[pivotRow]);
            }

            const double pivot = A[col][col];
            for (int row = col + 1; row < 3; ++row)
            {
                const double factor = A[row][col] / pivot;
                A[row][col] = 0.0;
                for (int c = col + 1; c < 3; ++c)
                {
                    A[row][c] -= factor * A[col][c];
                }
                b[row] -= factor * b[col];
            }
        }

        // Back substitution
        for (int row = 2; row >= 0; --row)
        {
            double sum = b[row];
            for (int c = row + 1; c < 3; ++c)
            {
                sum -= A[row][c] * x[c];
            }
            if (std::fabs(A[row][row]) <= pivotTolerance)
            {
                return false;
            }
            x[row] = sum / A[row][row];
            if (!GeometryUtils::isFiniteValue(x[row]))
            {
                return false;
            }
        }

        return true;
    }

    CircleFitResult CircleFitter::fit(const std::vector<GridPoint>& selectedPoints)
    {
        CircleFitResult result;
        const std::size_t n = selectedPoints.size();

        if (n == 0)
        {
            result.statusMessage = "Error: No points selected. Select at least 3 points.";
            return result;
        }
        if (n < 3)
        {
            result.statusMessage = "Error: Insufficient points (need at least 3 non-collinear points).";
            return result;
        }

        // Mean-center coordinates for numerical conditioning.
        double meanX = 0.0;
        double meanY = 0.0;
        for (std::size_t i = 0; i < n; ++i)
        {
            meanX += selectedPoints[i].x;
            meanY += selectedPoints[i].y;
        }
        meanX /= static_cast<double>(n);
        meanY /= static_cast<double>(n);

        double sumUU = 0.0;
        double sumUV = 0.0;
        double sumVV = 0.0;
        double sumU = 0.0;
        double sumV = 0.0;
        double sumU_R2 = 0.0;
        double sumV_R2 = 0.0;
        double sumR2 = 0.0;

        for (std::size_t i = 0; i < n; ++i)
        {
            const double u = selectedPoints[i].x - meanX;
            const double v = selectedPoints[i].y - meanY;
            const double r2 = u * u + v * v;

            sumUU += u * u;
            sumUV += u * v;
            sumVV += v * v;
            sumU += u;
            sumV += v;
            sumU_R2 += u * r2;
            sumV_R2 += v * r2;
            sumR2 += r2;
        }

        double M[3][3] = {
            { sumUU, sumUV, sumU },
            { sumUV, sumVV, sumV },
            { sumU,  sumV,  static_cast<double>(n) }
        };

        double rhs[3] = {
            -sumU_R2,
            -sumV_R2,
            -sumR2
        };

        double coeffs[3] = { 0.0, 0.0, 0.0 };
        if (!solveLinearSystem3x3(M, rhs, coeffs))
        {
            result.statusMessage = "Error: Degenerate input (collinear, repeated, or ill-conditioned points).";
            return result;
        }

        const double A = coeffs[0];
        const double B = coeffs[1];
        const double C = coeffs[2];

        const double uc = -0.5 * A;
        const double vc = -0.5 * B;
        const double radiusSq = 0.25 * (A * A + B * B) - C;

        if (!GeometryUtils::isFiniteValue(radiusSq) || radiusSq <= GeometryUtils::EPSILON)
        {
            result.statusMessage = "Error: Invalid fitted radius (non-positive or non-finite).";
            return result;
        }

        const double centerX = meanX + uc;
        const double centerY = meanY + vc;
        const double radius = std::sqrt(radiusSq);

        if (!GeometryUtils::isFiniteValue(centerX) ||
            !GeometryUtils::isFiniteValue(centerY) ||
            !GeometryUtils::isFiniteValue(radius))
        {
            result.statusMessage = "Error: Non-finite circle parameters computed.";
            return result;
        }

        result.isValid = true;
        result.centerX = centerX;
        result.centerY = centerY;
        result.radius = radius;
        result.statusMessage = "Fit status: Successful";
        return result;
    }
}
