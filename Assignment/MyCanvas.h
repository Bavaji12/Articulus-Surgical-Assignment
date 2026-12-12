#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "GridGeometry.h"
#include <string>
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    void ensureGrid();
    void drawGrid();
    void resetRasterization();
    void updateRasterization();

    std::vector<std::size_t> _circumferencePoints;
    GLuint _gridWidth;
    GLuint _gridHeight;
    GridGeometry::Transform _gridTransform;
    bool _gridReady;
    bool _dragging;
    bool _hasCircle;
    GridGeometry::Coordinate _circleCenterGrid;
    double _circleCenterCanvasX;
    double _circleCenterCanvasY;
    double _circleRadiusGrid;
    double _circleRadiusCanvas;
    GLuint _circleCanvasWidth;
    GLuint _circleCanvasHeight;
    double _innerRadius;
    double _outerRadius;
    std::string _rasterizationMessage;
};

#endif // MyCanvas_h
