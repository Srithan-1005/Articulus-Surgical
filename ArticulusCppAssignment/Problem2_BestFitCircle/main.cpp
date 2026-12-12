#include "Problem2Canvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    Problem2Canvas* canvas = new Problem2Canvas();
    canvas->create(600, 650, "Articulus Assignment - Problem 2: Best-Fit Circle");
    glutMainLoop();
    return 0;
}
