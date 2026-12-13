
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;

private:
    int centerX = 0;
    int centerY = 0;
    double radius = 0.0;
    bool isDragging = false;
    bool hasCircle = false;
};

#endif // MyCanvas_h
