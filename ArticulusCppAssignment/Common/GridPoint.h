#ifndef GRID_POINT_H
#define GRID_POINT_H

namespace Articulus
{
    static const int GRID_ROWS = 20;
    static const int GRID_COLUMNS = 20;
    static const int TOTAL_POINTS = GRID_ROWS * GRID_COLUMNS; // 400

    struct GridPoint
    {
        int row;
        int column;
        double x;
        double y;
        bool isSelected;

        GridPoint()
            : row(0)
            , column(0)
            , x(0.0)
            , y(0.0)
            , isSelected(false)
        {
        }

        GridPoint(int r, int c, double px, double py, bool selected = false)
            : row(r)
            , column(c)
            , x(px)
            , y(py)
            , isSelected(selected)
        {
        }
    };
}

#endif // GRID_POINT_H
