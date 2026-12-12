#ifndef BestFitCanvas_h
#define BestFitCanvas_h

#include "Canvas.h"
#include "CircleFit.h"
#include "GridGeometry.h"
#include <string>
#include <vector>

class BestFitCanvas : public Canvas
{
public:
    BestFitCanvas();
    virtual ~BestFitCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void ensureGrid();
    void drawGrid();
    bool findNearestGridPoint(int x, int y, std::size_t& index) const;
    void updateTitle();
    void calculateFit();

    GridGeometry::Transform _gridTransform;
    GLuint _gridWidth;
    GLuint _gridHeight;
    bool _gridReady;
    std::vector<std::size_t> _selectedPoints;
    bool _hasFit;
    CircleFit::Result _fitResult;
    std::string _fitMessage;
};

#endif
