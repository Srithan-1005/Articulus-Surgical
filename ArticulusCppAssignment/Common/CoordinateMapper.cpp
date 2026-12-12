#include "CoordinateMapper.h"
#include "GridPoint.h"
#include <algorithm>

namespace Articulus
{
    const double CoordinateMapper::MARGIN_RATIO = 0.08;
    const double CoordinateMapper::MIN_MARGIN_PX = 30.0;
    const double CoordinateMapper::STATUS_AREA_PX = 52.0;
    const double CoordinateMapper::SELECTION_THRESHOLD_FACTOR = 0.45;

    CoordinateMapper::CoordinateMapper()
        : _canvasWidth(0)
        , _canvasHeight(0)
        , _originX(0.0)
        , _originY(0.0)
        , _spacing(1.0)
    {
    }

    void CoordinateMapper::updateCanvasSize(int width, int height)
    {
        _canvasWidth = (width > 1) ? width : 1;
        _canvasHeight = (height > 1) ? height : 1;

        const double minDim = static_cast<double>(std::min(_canvasWidth, _canvasHeight));
        const double margin = std::max(MIN_MARGIN_PX, minDim * MARGIN_RATIO);

        const double availWidth = std::max(1.0, static_cast<double>(_canvasWidth) - 2.0 * margin);
        const double availHeight = std::max(1.0, static_cast<double>(_canvasHeight) - 2.0 * margin - STATUS_AREA_PX);

        const double spacingX = availWidth / static_cast<double>(GRID_COLUMNS - 1);
        const double spacingY = availHeight / static_cast<double>(GRID_ROWS - 1);
        _spacing = std::max(1.0, std::min(spacingX, spacingY));

        const double gridWidth = _spacing * static_cast<double>(GRID_COLUMNS - 1);
        const double gridHeight = _spacing * static_cast<double>(GRID_ROWS - 1);

        // Center horizontally; center vertically in the region below the status bar.
        _originX = (static_cast<double>(_canvasWidth) - gridWidth) * 0.5;
        _originY = STATUS_AREA_PX + (static_cast<double>(_canvasHeight) - STATUS_AREA_PX - gridHeight) * 0.5;
    }

    void CoordinateMapper::gridToCanvas(int row, int col, double& outX, double& outY) const
    {
        outX = _originX + static_cast<double>(col) * _spacing;
        outY = _originY + static_cast<double>(row) * _spacing;
    }

    void CoordinateMapper::canvasToGrid(double canvasX, double canvasY, double& outRow, double& outCol) const
    {
        outCol = (canvasX - _originX) / _spacing;
        outRow = (canvasY - _originY) / _spacing;
    }

    double CoordinateMapper::getGridSpacing() const
    {
        return _spacing;
    }

    double CoordinateMapper::getSelectionThreshold() const
    {
        return _spacing * SELECTION_THRESHOLD_FACTOR;
    }

    double CoordinateMapper::getOriginX() const
    {
        return _originX;
    }

    double CoordinateMapper::getOriginY() const
    {
        return _originY;
    }

    int CoordinateMapper::getCanvasWidth() const
    {
        return _canvasWidth;
    }

    int CoordinateMapper::getCanvasHeight() const
    {
        return _canvasHeight;
    }
}
