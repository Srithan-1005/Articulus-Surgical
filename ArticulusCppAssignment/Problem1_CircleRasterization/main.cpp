#include "Problem1Canvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    Problem1Canvas* canvas = new Problem1Canvas();
    canvas->create(600, 650, "Articulus Assignment - Problem 1: Circle Rasterization");
    glutMainLoop();
    return 0;
}
