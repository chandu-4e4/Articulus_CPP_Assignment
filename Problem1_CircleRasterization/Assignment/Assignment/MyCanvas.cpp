
#include "MyCanvas.h"
#include <iostream>
#include <cmath>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    int rows = 20;
    int cols = 20;

    int gapX = _width / cols;
    int gapY = _height / rows;
    double tolerance = (gapX < gapY ? gapX : gapY) / 2.0;
    double minDistance = 0.0;
    double maxDistance = 0.0;
    bool foundPoint = false;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int x = j * gapX + gapX / 2;
            int y = i * gapY + gapY / 2;

            double dx = x - centerX;
            double dy = y - centerY;

            double distance = std::sqrt(dx * dx + dy * dy);
            double error = std::abs(distance - radius);
            if (hasCircle && !isDragging && error <= tolerance)
            {
                drawPoint(x, y, 0, 0, 255);

                if (!foundPoint)
                {
                    minDistance = distance;
                    maxDistance = distance;
                    foundPoint = true;
                }
                else
                {
                    if (distance < minDistance)
                    {
                        minDistance = distance;
                    }

                    if (distance > maxDistance)
                    {
                        maxDistance = distance;
                    }
                }
            }
            else
            {
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }

    if (hasCircle && radius > 0)
    {
        if (!isDragging)
        {
            glLineWidth(3.0f);
        }

        drawCircle(centerX, centerY,
            static_cast<GLuint>(radius),
            0, 0, 255);

        glLineWidth(1.3f);
    }
    if (hasCircle && !isDragging && foundPoint)
    {
        glLineWidth(1.3f);

        drawCircle(centerX, centerY,
            static_cast<GLuint>(std::floor(minDistance)),
            255, 0, 0);

        drawCircle(centerX, centerY,
            static_cast<GLuint>(std::ceil(maxDistance)),
            255, 0, 0);
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            centerX = x;
            centerY = y;
            radius = 0.0;
            isDragging = true;
            hasCircle = true;
        }
        else if (state == GLUT_UP && isDragging)
        {
            double dx = static_cast<double>(x) - centerX;
            double dy = static_cast<double>(y) - centerY;

            radius = std::sqrt(dx * dx + dy * dy);
            isDragging = false;

            std::cout << "Circle radius: " << radius << std::endl;
        }
    }

    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:
        exit(0);
        break;

    case 'r':
    case 'R':
        hasCircle = false;
        isDragging = false;
        radius = 0.0;
        break;

    default:
        break;
    }

    refresh();
}

void MyCanvas::onMouseMove(int x, int y)
{
    if (isDragging)
    {
        double dx = static_cast<double>(x) - centerX;
        double dy = static_cast<double>(y) - centerY;

        radius = std::sqrt(dx * dx + dy * dy);

        refresh();
    }
}
