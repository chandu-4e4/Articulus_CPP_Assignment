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
    static const int rows = 20;
    static const int cols = 20;

    bool selected[rows][cols] = {};
    bool hasCircle = false;

    double centerX = 0.0;
    double centerY = 0.0;
    double radius = 0.0;

    void calculateBestFitCircle();

    bool hasEllipse = false;

    double ellipseCenterX = 0.0;
    double ellipseCenterY = 0.0;

    double majorAxis = 0.0;
    double minorAxis = 0.0;

    double rotationAngle = 0.0;

    void calculateBestFitEllipse();
    void drawBestFitEllipse();
};

#endif
