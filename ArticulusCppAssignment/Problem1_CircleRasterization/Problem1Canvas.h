#ifndef PROBLEM1_CANVAS_H
#define PROBLEM1_CANVAS_H

#include "../Framework/Canvas.h"
#include "../Common/GridModel.h"
#include "CircleRasterizer.h"

class Problem1Canvas : public Canvas
{
public:
    enum InteractionState
    {
        STATE_IDLE,
        STATE_DRAWING,
        STATE_COMPLETED
    };

    Problem1Canvas();
    virtual ~Problem1Canvas();

    void reshape(GLuint width, GLuint height) override;
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    void resetAll();
    void renderGrid();
    void renderCircles();
    void renderStatus();

    Articulus::GridModel _grid;
    InteractionState _state;
    double _centerX;
    double _centerY;
    double _radius;
    Articulus::RasterizationResult _result;
};

#endif // PROBLEM1_CANVAS_H
