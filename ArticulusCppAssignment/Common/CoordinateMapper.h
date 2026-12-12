#ifndef COORDINATE_MAPPER_H
#define COORDINATE_MAPPER_H

namespace Articulus
{
    //! Maps between logical 20x20 grid indices and canvas pixel coordinates
    //! (top-left origin, X right, Y down). Keeps the grid square and centered
    //! with consistent margins across window resizes.
    class CoordinateMapper
    {
    public:
        CoordinateMapper();

        //! Updates the mapping for a new canvas size in pixels.
        void updateCanvasSize(int width, int height);

        //! Converts logical (row, col) to canvas pixel coordinates (x, y).
        void gridToCanvas(int row, int col, double& outX, double& outY) const;

        //! Converts canvas pixel coordinates (x, y) to continuous logical grid coordinates.
        void canvasToGrid(double canvasX, double canvasY, double& outRow, double& outCol) const;

        //! Returns the uniform spacing in pixels between adjacent grid points.
        double getGridSpacing() const;

        //! Returns the maximum distance in pixels for a valid point-selection click.
        double getSelectionThreshold() const;

        //! Returns the canvas X coordinate of the top-left grid point (0, 0).
        double getOriginX() const;

        //! Returns the canvas Y coordinate of the top-left grid point (0, 0).
        double getOriginY() const;

        int getCanvasWidth() const;
        int getCanvasHeight() const;

    private:
        static const double MARGIN_RATIO;
        static const double MIN_MARGIN_PX;
        static const double STATUS_AREA_PX;
        static const double SELECTION_THRESHOLD_FACTOR;

        int _canvasWidth;
        int _canvasHeight;
        double _originX;
        double _originY;
        double _spacing;
    };
}

#endif // COORDINATE_MAPPER_H
