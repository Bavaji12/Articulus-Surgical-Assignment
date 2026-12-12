#include "BestFitCanvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    BestFitCanvas* canvas = new BestFitCanvas();
    canvas->create(512, 512,
        "Problem 2 - Best-Fit Circle | Click points | G: fit | C: clear | Esc: quit");
    glutMainLoop();
    return 0;
}
