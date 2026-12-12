#ifndef PROBLEM2_CANVAS_H
#define PROBLEM2_CANVAS_H

#include "../Framework/Canvas.h"
#include "../Common/GridModel.h"
#include "CircleFitter.h"

class Problem2Canvas : public Canvas
{
public:
    Problem2Canvas();
    virtual ~Problem2Canvas();

    void reshape(GLuint width, GLuint height) override;
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void renderGrid();
    void renderFittedCircle();
    void renderStatus();

    Articulus::GridModel _grid;
    Articulus::CircleFitResult _fitResult;
};

#endif // PROBLEM2_CANVAS_H
