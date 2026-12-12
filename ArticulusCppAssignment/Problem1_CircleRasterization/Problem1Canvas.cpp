#include "Problem1Canvas.h"
#include "../Common/GeometryUtils.h"
#include <cmath>
#include <sstream>
#include <iomanip>

Problem1Canvas::Problem1Canvas()
    : _state(STATE_IDLE)
    , _centerX(0.0)
    , _centerY(0.0)
    , _radius(0.0)
{
}

Problem1Canvas::~Problem1Canvas()
{
}

void Problem1Canvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);
    _grid.updateLayout(static_cast<int>(width), static_cast<int>(height));
}

void Problem1Canvas::resetAll()
{
    _state = STATE_IDLE;
    _centerX = 0.0;
    _centerY = 0.0;
    _radius = 0.0;
    _result = Articulus::RasterizationResult();
    _grid.resetSelection();
}

void Problem1Canvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
    {
        return;
    }

    if (state == GLUT_DOWN)
    {
        _grid.resetSelection();
        _result = Articulus::RasterizationResult();
        _centerX = static_cast<double>(x);
        _centerY = static_cast<double>(y);
        _radius = 0.0;
        _state = STATE_DRAWING;
        refresh();
    }
    else if (state == GLUT_UP && _state == STATE_DRAWING)
    {
        _radius = Articulus::GeometryUtils::euclideanDistance(
            _centerX, _centerY, static_cast<double>(x), static_cast<double>(y));

        _result = Articulus::CircleRasterizer::rasterize(
            _grid.getPoints(),
            _centerX,
            _centerY,
            _radius,
            _grid.getMapper().getGridSpacing());

        for (std::size_t i = 0; i < _result.selectedIndices.size(); ++i)
        {
            _grid.setPointSelected(_result.selectedIndices[i], true);
        }

        _state = STATE_COMPLETED;
        refresh();
    }
}

void Problem1Canvas::onMouseMotion(int x, int y)
{
    if (_state == STATE_DRAWING)
    {
        _radius = Articulus::GeometryUtils::euclideanDistance(
            _centerX, _centerY, static_cast<double>(x), static_cast<double>(y));
        refresh();
    }
}

void Problem1Canvas::onKeyboard(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
    case 'c':
    case 'C':
        resetAll();
        refresh();
        break;
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
}

void Problem1Canvas::renderGrid()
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

void Problem1Canvas::renderCircles()
{
    if (_state == STATE_IDLE || _radius <= 0.5)
    {
        return;
    }

    const GLint cx = static_cast<GLint>(std::floor(_centerX + 0.5));
    const GLint cy = static_cast<GLint>(std::floor(_centerY + 0.5));
    const GLuint r = static_cast<GLuint>(std::floor(_radius + 0.5));

    // Original user-defined circle: thick blue
    glLineWidth(2.8f);
    drawCircle(cx, cy, r, 0, 90, 220);

    if (_state == STATE_COMPLETED && _result.isValid)
    {
        // Inner and outer bounding circles: thin red
        glLineWidth(1.0f);
        const GLuint innerR = static_cast<GLuint>(std::floor(_result.innerRadius + 0.5));
        const GLuint outerR = static_cast<GLuint>(std::floor(_result.outerRadius + 0.5));
        if (innerR > 0)
        {
            drawCircle(cx, cy, innerR, 210, 40, 40);
        }
        if (outerR > 0)
        {
            drawCircle(cx, cy, outerR, 210, 40, 40);
        }
    }

    // Restore default line width
    glLineWidth(1.3f);
}

void Problem1Canvas::renderStatus()
{
    drawText(12, 18, "Problem 1: Circle Rasterization | Left-Drag: Draw Circle | C: Clear | ESC: Exit", 30, 30, 30);

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);
    if (_state == STATE_IDLE)
    {
        oss << "Status: Idle - Click and drag on the canvas to draw a circle.";
    }
    else if (_state == STATE_DRAWING)
    {
        oss << "Status: Drawing | Center: (" << _centerX << ", " << _centerY << ") | Radius: " << _radius;
    }
    else
    {
        oss << "Status: Completed | Selected: " << _result.selectedIndices.size()
            << " | R: " << _radius;
        if (_result.isValid)
        {
            oss << " | Inner: " << _result.innerRadius << " | Outer: " << _result.outerRadius;
        }
        else
        {
            oss << " | No representative grid points found";
        }
    }
    drawText(12, 36, oss.str(), 60, 60, 60);
}

void Problem1Canvas::display()
{
    clear();
    renderGrid();
    renderCircles();
    renderStatus();
    swapBuffers();
}
