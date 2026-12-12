#ifndef CIRCLE_FITTER_H
#define CIRCLE_FITTER_H

#include "../Common/GridPoint.h"
#include <vector>
#include <string>

namespace Articulus
{
    struct CircleFitResult
    {
        bool isValid;
        double centerX;
        double centerY;
        double radius;
        std::string statusMessage;

        CircleFitResult()
            : isValid(false)
            , centerX(0.0)
            , centerY(0.0)
            , radius(0.0)
            , statusMessage("Ready - Select at least 3 non-collinear points, then press G.")
        {
        }
    };

    //! Algebraic least-squares circle fitter using mean-centered coordinates
    //! and Gaussian elimination with partial pivoting.
    class CircleFitter
    {
    public:
        static CircleFitResult fit(const std::vector<GridPoint>& selectedPoints);

    private:
        //! Solves a 3x3 linear system A*x = b using Gaussian elimination with partial pivoting.
        //! Returns false if the matrix is singular or numerically ill-conditioned.
        static bool solveLinearSystem3x3(double A[3][3], double b[3], double x[3]);
    };
}

#endif // CIRCLE_FITTER_H
