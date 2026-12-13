
# Articulus - C++ Software Engineer Assignment

## Candidate Details

- Name: Sai Chandu Dammagalla
- Language: C++
- IDE: Microsoft Visual Studio
- Platform: Windows
- Build Configuration: Debug | Win32

## Project Overview

This assignment implements interactive computational
geometry applications using C++, OpenGL and GLUT.

The submission contains three independent projects:

1. Problem 1 - Circle Rasterization
2. Problem 2 - Best-Fit Circle
3. Extra Credit - Best-Fit Ellipse

## Problem 1 - Circle Rasterization

### Features

- Displays a 20 x 20 grid containing 400 gray points.
- Allows interactive circle drawing using the mouse.
- Calculates the circle radius using Euclidean distance.
- Highlights the selected rasterized points in blue.
- Displays the original circle in blue.
- Displays the inner and outer circles in red.
- Resets the previous result when drawing a new circle.

### Controls

- Left mouse button: Set the circle center.
- Mouse drag: Adjust the circle radius.
- Release mouse button: Complete circle rasterization.
- Esc: Exit the application.
- R: Reset the grid and clear the circle.

## Problem 2 - Best-Fit Circle

### Features

- Displays a 20 x 20 grid.
- Supports point selection and deselection.
- Displays selected points in blue.
- Calculates a best-fit circle using algebraic least squares.
- Solves the normal equations using Gaussian elimination
  with partial pivoting.
- Handles insufficient and collinear point selections.

### Controls

- Left mouse click: Select or deselect a point.
- G: Generate the best-fit circle.
- C: Clear all selected points and the circle.
- Esc: Exit the application.

## Extra Credit - Best-Fit Ellipse

### Features

- Supports interactive point selection.
- Calculates ellipse parameters using normalized
  algebraic least-squares fitting.
- Determines the ellipse center, semi-major axis,
  semi-minor axis and rotation angle.
- Supports horizontal, vertical and rotated ellipses.
- Rejects insufficient and degenerate point selections.
- Removes the previous ellipse when selection changes.

### Controls

- Left mouse click: Select or deselect a point.
- G: Generate the best-fit ellipse.
- C: Clear all selected points and the ellipse.
- Esc: Exit the application.

## Dependencies

- Microsoft Visual Studio with C++ development tools
- Windows SDK
- OpenGL
- GLUT (glut.h, glut32.lib and glut32.dll)

No additional third-party mathematical libraries
are required.

## Build and Run Instructions

1. Extract the submitted ZIP file.
2. Open the required project folder.
3. Open the Assignment.sln file.
4. Select Debug configuration and Win32 platform.
5. Select Build > Rebuild Solution.
6. Press Ctrl + F5 to run the application.

Each project can be built and executed independently.

## Algorithms Used

- Euclidean distance calculation
- Circle rasterization using grid points
- Algebraic least-squares circle fitting
- Normalized algebraic least-squares ellipse fitting
- Gaussian elimination with partial pivoting
- OpenGL rendering and coordinate transformation

## Testing

Manual functional testing was performed for all
three projects.

| Project | Tests Passed |
|---------|--------------|
| Circle Rasterization | 8/8 |
| Best-Fit Circle | 10/10 |
| Best-Fit Ellipse | 12/12 |
| Total | 30/30 |

## Known Limitations

- Grid resolution is fixed at 20 x 20.
- Circle fitting requires at least three
  suitably positioned points.
- Ellipse fitting requires at least five
  suitably positioned points.
- Irregular point configurations may produce
  invalid algebraic fits and are rejected.
- The projects are configured for Win32.

## Documentation

The Documentation folder contains algorithm
explanations, testing results and application
screenshots.
