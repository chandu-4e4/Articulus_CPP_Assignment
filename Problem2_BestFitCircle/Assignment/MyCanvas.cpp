#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <algorithm>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    int gapX = _width / cols;
    int gapY = _height / rows;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int x = j * gapX + gapX / 2;
            int y = i * gapY + gapY / 2;

            if (selected[i][j])
            {
                drawPoint(x, y, 0, 0, 255);
            }
            else
            {
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }
    if (hasCircle && radius > 0)
    {
        drawCircle(
            static_cast<GLint>(centerX),
            static_cast<GLint>(centerY),
            static_cast<GLuint>(radius),
            0, 0, 255
        );
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
    {
        return;
    }

    int gapX = _width / cols;
    int gapY = _height / rows;

    if (gapX <= 0 || gapY <= 0)
    {
        return;
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int pointX = j * gapX + gapX / 2;
            int pointY = i * gapY + gapY / 2;

            double dx = x - pointX;
            double dy = y - pointY;

            double distance = std::sqrt(dx * dx + dy * dy);

            if (distance <= 5.0)
            {
                selected[i][j] = !selected[i][j];
                hasCircle = false;
                refresh();
                return;
            }
        }
    }
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27)
    {
        std::exit(0);
    }
    else if (key == 'c' || key == 'C')
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                selected[i][j] = false;
            }
        }

        hasCircle = false;
        centerX = 0.0;
        centerY = 0.0;
        radius = 0.0;

        refresh();
    }
    else if (key == 'g' || key == 'G')
    {
        calculateBestFitCircle();
        refresh();
    }
}
void MyCanvas::onMouseMove(int, int)
{
}

void MyCanvas::calculateBestFitCircle()
{
    hasCircle = false;

    int gapX = _width / cols;
    int gapY = _height / rows;

    double matrix[3][4] = {};
    int count = 0;

    // Collect selected points and construct equations.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (!selected[i][j])
                continue;

            double x = j * gapX + gapX / 2;
            double y = i * gapY + gapY / 2;

            double values[3] = { x, y, 1.0 };
            double result = -(x * x + y * y);

            for (int a = 0; a < 3; a++)
            {
                for (int b = 0; b < 3; b++)
                {
                    matrix[a][b] += values[a] * values[b];
                }

                matrix[a][3] += values[a] * result;
            }

            count++;
        }
    }

    // A circle requires at least three points.
    if (count < 3)
    {
        std::cout << "Select at least 3 points."
            << std::endl;
        return;
    }

    // Solve equations using Gaussian elimination.
    for (int i = 0; i < 3; i++)
    {
        int pivot = i;

        for (int j = i + 1; j < 3; j++)
        {
            if (std::abs(matrix[j][i]) >
                std::abs(matrix[pivot][i]))
            {
                pivot = j;
            }
        }

        if (std::abs(matrix[pivot][i]) < 1e-9)
        {
            std::cout << "Cannot fit a valid circle."
                << std::endl;
            return;
        }

        for (int j = 0; j < 4; j++)
        {
            std::swap(matrix[i][j], matrix[pivot][j]);
        }

        double divisor = matrix[i][i];

        for (int j = 0; j < 4; j++)
        {
            matrix[i][j] /= divisor;
        }

        for (int k = 0; k < 3; k++)
        {
            if (k == i)
                continue;

            double factor = matrix[k][i];

            for (int j = 0; j < 4; j++)
            {
                matrix[k][j] -= factor * matrix[i][j];
            }
        }
    }

    double A = matrix[0][3];
    double B = matrix[1][3];
    double C = matrix[2][3];

    centerX = -A / 2.0;
    centerY = -B / 2.0;

    double radiusSquared =
        centerX * centerX + centerY * centerY - C;

    if (radiusSquared <= 0 ||
        !std::isfinite(radiusSquared))
    {
        std::cout << "Invalid circle radius."
            << std::endl;
        return;
    }

    radius = std::sqrt(radiusSquared);
    hasCircle = true;

    std::cout << "Center X: " << centerX << std::endl;
    std::cout << "Center Y: " << centerY << std::endl;
    std::cout << "Radius: " << radius << std::endl;
}
