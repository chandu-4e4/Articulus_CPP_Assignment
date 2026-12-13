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
    if (hasEllipse)
    {
        drawBestFitEllipse();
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
                hasEllipse = false;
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
        hasEllipse = false;

        ellipseCenterX = 0.0;
        ellipseCenterY = 0.0;
        majorAxis = 0.0;
        minorAxis = 0.0;
        rotationAngle = 0.0;

        refresh();
    }
    else if (key == 'g' || key == 'G')
    {
        hasCircle = false;
        calculateBestFitEllipse();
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

void MyCanvas::calculateBestFitEllipse()
{
    hasEllipse = false;

    int gapX = _width / cols;
    int gapY = _height / rows;

    if (gapX <= 0 || gapY <= 0)
        return;

    int count = 0;

    double meanX = 0.0;
    double meanY = 0.0;

    // Calculate the mean of selected points.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (!selected[i][j])
                continue;

            meanX += j * gapX + gapX / 2;
            meanY += i * gapY + gapY / 2;

            count++;
        }
    }

    if (count < 5)
    {
        std::cout << "Select at least 5 points."
            << std::endl;
        return;
    }

    meanX /= count;
    meanY /= count;

    // Normalize coordinates for numerical stability.
    double scale = 0.0;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (!selected[i][j])
                continue;

            double x = j * gapX + gapX / 2 - meanX;
            double y = i * gapY + gapY / 2 - meanY;

            scale += x * x + y * y;
        }
    }

    scale = std::sqrt(scale / count);

    if (scale < 1e-9)
        return;

    double matrix[5][6] = {};

    // Construct least-squares equations.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (!selected[i][j])
                continue;

            double x =
                (j * gapX + gapX / 2 - meanX) / scale;

            double y =
                (i * gapY + gapY / 2 - meanY) / scale;

            double values[5] =
            {
                x * x,
                x * y,
                y * y,
                x,
                y
            };

            for (int a = 0; a < 5; a++)
            {
                for (int b = 0; b < 5; b++)
                {
                    matrix[a][b] +=
                        values[a] * values[b];
                }

                matrix[a][5] += values[a];
            }
        }
    }

    // Solve equations using Gaussian elimination.
    for (int i = 0; i < 5; i++)
    {
        int pivot = i;

        for (int j = i + 1; j < 5; j++)
        {
            if (std::abs(matrix[j][i]) >
                std::abs(matrix[pivot][i]))
            {
                pivot = j;
            }
        }

        if (std::abs(matrix[pivot][i]) < 1e-9)
        {
            std::cout << "Cannot fit a valid ellipse."
                << std::endl;
            return;
        }

        for (int j = 0; j < 6; j++)
        {
            std::swap(matrix[i][j],
                matrix[pivot][j]);
        }

        double divisor = matrix[i][i];

        for (int j = 0; j < 6; j++)
        {
            matrix[i][j] /= divisor;
        }

        for (int k = 0; k < 5; k++)
        {
            if (k == i)
                continue;

            double factor = matrix[k][i];

            for (int j = 0; j < 6; j++)
            {
                matrix[k][j] -=
                    factor * matrix[i][j];
            }
        }
    }

    double A = matrix[0][5];
    double B = matrix[1][5];
    double C = matrix[2][5];
    double D = matrix[3][5];
    double E = matrix[4][5];

    double denominator = 4.0 * A * C - B * B;

    // Verify that the fitted equation represents an ellipse.
    if (denominator <= 1e-9 || A <= 0.0 || C <= 0.0)
    {
        std::cout << "Cannot fit a valid ellipse."
            << std::endl;
        return;
    }

    // Calculate the normalized ellipse center.
    double cx = (B * E - 2.0 * C * D)
        / denominator;

    double cy = (B * D - 2.0 * A * E)
        / denominator;

    double value = 1.0
        - (A * cx * cx + B * cx * cy
            + C * cy * cy + D * cx + E * cy);

    double difference = std::sqrt(
        (A - C) * (A - C) + B * B
    );

    double lambda1 = (A + C - difference) / 2.0;
    double lambda2 = (A + C + difference) / 2.0;

    if (value <= 0.0 ||
        lambda1 <= 1e-9 ||
        lambda2 <= 1e-9)
    {
        std::cout << "Invalid ellipse dimensions."
            << std::endl;
        return;
    }

    // Calculate ellipse semi-axis lengths.
    majorAxis = scale * std::sqrt(value / lambda1);
    minorAxis = scale * std::sqrt(value / lambda2);

    // Convert center back to canvas coordinates.
    ellipseCenterX = cx * scale + meanX;
    ellipseCenterY = cy * scale + meanY;

    // Calculate major-axis orientation in radians.
    rotationAngle = 0.5 * std::atan2(-B, C - A);

    if (!std::isfinite(majorAxis) ||
        !std::isfinite(minorAxis) ||
        !std::isfinite(ellipseCenterX) ||
        !std::isfinite(ellipseCenterY) ||
        !std::isfinite(rotationAngle))
    {
        std::cout << "Invalid ellipse parameters."
            << std::endl;
        return;
    }

    hasEllipse = true;

    std::cout << "Ellipse Center X: "
        << ellipseCenterX << std::endl;

    std::cout << "Ellipse Center Y: "
        << ellipseCenterY << std::endl;

    std::cout << "Semi-major Axis: "
        << majorAxis << std::endl;

    std::cout << "Semi-minor Axis: "
        << minorAxis << std::endl;

    std::cout << "Rotation Angle (radians): "
        << rotationAngle << std::endl;
}

void MyCanvas::drawBestFitEllipse()
{
    if (!hasEllipse)
        return;

    const double PI = 3.141592653589793;
    const int segments = 360;

    double cosAngle = std::cos(rotationAngle);
    double sinAngle = std::sin(rotationAngle);

    glColor3ub(0, 0, 255);
    glLineWidth(1.3f);

    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < segments; i++)
    {
        double theta = 2.0 * PI * i / segments;

        double x = majorAxis * std::cos(theta);
        double y = minorAxis * std::sin(theta);

        double rotatedX =
            x * cosAngle - y * sinAngle;

        double rotatedY =
            x * sinAngle + y * cosAngle;

        glVertex2d(
            ellipseCenterX + rotatedX,
            _height - (ellipseCenterY + rotatedY)
        );
    }

    glEnd();
}