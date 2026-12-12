#include "Problem2Canvas.h"
#include <cmath>
#include <sstream>
#include <iomanip>

Problem2Canvas::Problem2Canvas()
{
}

Problem2Canvas::~Problem2Canvas()
{
}

void Problem2Canvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);
    _grid.updateLayout(static_cast<int>(width), static_cast<int>(height));
    // Re-fit if a valid fit was already active so the circle scales with the grid.
    if (_fitResult.isValid)
    {
        _fitResult = Articulus::CircleFitter::fit(_grid.getSelectedPoints());
    }
}

void Problem2Canvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
    {
        return;
    }

    const int nearestIndex = _grid.findNearestPointIndex(static_cast<double>(x), static_cast<double>(y));
    if (nearestIndex >= 0)
    {
        _grid.togglePoint(nearestIndex);
        // Invalidate previous fit when selection changes.
        _fitResult = Articulus::CircleFitResult();
        refresh();
    }
}

void Problem2Canvas::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
    case 'g':
    case 'G':
        _fitResult = Articulus::CircleFitter::fit(_grid.getSelectedPoints());
        refresh();
        break;
    case 'c':
    case 'C':
        _grid.resetSelection();
        _fitResult = Articulus::CircleFitResult();
        refresh();
        break;
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
}

void Problem2Canvas::renderGrid()
{
    const std::vector<Articulus::GridPoint>& points = _grid.getPoints();
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const GLint px = static_cast<GLint>(std::floor(points[i].x + 0.5));
        const GLint py = static_cast<GLint>(std::floor(points[i].y + 0.5));
        if (points[i].isSelected)
        {
            drawPoint(px, py, 0, 90, 220);
        }
        else
        {
            drawPoint(px, py, 150, 150, 150);
        }
    }
}

void Problem2Canvas::renderFittedCircle()
{
    if (!_fitResult.isValid)
    {
        return;
    }

    const GLint cx = static_cast<GLint>(std::floor(_fitResult.centerX + 0.5));
    const GLint cy = static_cast<GLint>(std::floor(_fitResult.centerY + 0.5));
    const GLuint r = static_cast<GLuint>(std::floor(_fitResult.radius + 0.5));

    if (r > 0)
    {
        glLineWidth(2.4f);
        drawCircle(cx, cy, r, 0, 150, 60);
        glLineWidth(1.3f);
    }
}

void Problem2Canvas::renderStatus()
{
    drawText(12, 18, "Problem 2: Best-Fit Circle | Click: Toggle Point | G: Fit Circle | C: Clear | ESC: Exit", 30, 30, 30);

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);
    oss << "Selected points: " << _grid.getSelectedCount() << " | " << _fitResult.statusMessage;
    if (_fitResult.isValid)
    {
        oss << " | Center: (" << _fitResult.centerX << ", " << _fitResult.centerY << ") | Radius: " << _fitResult.radius;
    }
    drawText(12, 36, oss.str(), 60, 60, 60);
}

void Problem2Canvas::display()
{
    clear();
    renderGrid();
    renderFittedCircle();
    renderStatus();
    swapBuffers();
}
