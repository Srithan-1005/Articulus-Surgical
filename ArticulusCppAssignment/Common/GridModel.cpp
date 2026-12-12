#include "GridModel.h"
#include "GeometryUtils.h"

namespace Articulus
{
    GridModel::GridModel()
    {
        _points.reserve(TOTAL_POINTS);
        for (int r = 0; r < GRID_ROWS; ++r)
        {
            for (int c = 0; c < GRID_COLUMNS; ++c)
            {
                _points.push_back(GridPoint(r, c, 0.0, 0.0, false));
            }
        }
    }

    void GridModel::updateLayout(int canvasWidth, int height)
    {
        _mapper.updateCanvasSize(canvasWidth, height);
        for (std::size_t i = 0; i < _points.size(); ++i)
        {
            _mapper.gridToCanvas(_points[i].row, _points[i].column, _points[i].x, _points[i].y);
        }
    }

    int GridModel::findNearestPointIndex(double canvasX, double canvasY) const
    {
        if (_points.empty())
        {
            return -1;
        }

        const double threshold = _mapper.getSelectionThreshold();
        const double thresholdSq = threshold * threshold;

        int bestIndex = -1;
        double bestDistSq = thresholdSq;

        for (std::size_t i = 0; i < _points.size(); ++i)
        {
            const double distSq = GeometryUtils::squaredDistance(canvasX, canvasY, _points[i].x, _points[i].y);
            if (distSq <= bestDistSq)
            {
                bestDistSq = distSq;
                bestIndex = static_cast<int>(i);
            }
        }

        return bestIndex;
    }

    bool GridModel::togglePoint(int index)
    {
        if (index < 0 || index >= static_cast<int>(_points.size()))
        {
            return false;
        }
        _points[static_cast<std::size_t>(index)].isSelected = !_points[static_cast<std::size_t>(index)].isSelected;
        return true;
    }

    void GridModel::setPointSelected(int index, bool selected)
    {
        if (index >= 0 && index < static_cast<int>(_points.size()))
        {
            _points[static_cast<std::size_t>(index)].isSelected = selected;
        }
    }

    void GridModel::resetSelection()
    {
        for (std::size_t i = 0; i < _points.size(); ++i)
        {
            _points[i].isSelected = false;
        }
    }

    const std::vector<GridPoint>& GridModel::getPoints() const
    {
        return _points;
    }

    std::vector<GridPoint> GridModel::getSelectedPoints() const
    {
        std::vector<GridPoint> selected;
        for (std::size_t i = 0; i < _points.size(); ++i)
        {
            if (_points[i].isSelected)
            {
                selected.push_back(_points[i]);
            }
        }
        return selected;
    }

    std::vector<int> GridModel::getSelectedIndices() const
    {
        std::vector<int> indices;
        for (std::size_t i = 0; i < _points.size(); ++i)
        {
            if (_points[i].isSelected)
            {
                indices.push_back(static_cast<int>(i));
            }
        }
        return indices;
    }

    int GridModel::getSelectedCount() const
    {
        int count = 0;
        for (std::size_t i = 0; i < _points.size(); ++i)
        {
            if (_points[i].isSelected)
            {
                ++count;
            }
        }
        return count;
    }

    const CoordinateMapper& GridModel::getMapper() const
    {
        return _mapper;
    }
}
