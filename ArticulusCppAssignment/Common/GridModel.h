#ifndef GRID_MODEL_H
#define GRID_MODEL_H

#include "GridPoint.h"
#include "CoordinateMapper.h"
#include <vector>

namespace Articulus
{
    //! Manages the 20x20 (400-point) grid, its canvas coordinates, and point selection state.
    class GridModel
    {
    public:
        GridModel();

        //! Updates all 400 grid point canvas coordinates for the given window size.
        //! Preserves existing selection states.
        void updateLayout(int canvasWidth, int canvasHeight);

        //! Returns the index [0, 399] of the nearest grid point within the selection threshold,
        //! or -1 if no point is within the threshold.
        int findNearestPointIndex(double canvasX, double canvasY) const;

        //! Toggles the selection state of the point at index.
        bool togglePoint(int index);

        //! Sets the selection state of the point at index.
        void setPointSelected(int index, bool selected);

        //! Resets all 400 points to unselected (gray).
        void resetSelection();

        //! Returns all 400 grid points.
        const std::vector<GridPoint>& getPoints() const;

        //! Returns only the currently selected grid points.
        std::vector<GridPoint> getSelectedPoints() const;

        //! Returns the indices of all currently selected grid points.
        std::vector<int> getSelectedIndices() const;

        //! Returns the number of currently selected grid points.
        int getSelectedCount() const;

        //! Returns the underlying coordinate mapper.
        const CoordinateMapper& getMapper() const;

    private:
        std::vector<GridPoint> _points;
        CoordinateMapper _mapper;
    };
}

#endif // GRID_MODEL_H
