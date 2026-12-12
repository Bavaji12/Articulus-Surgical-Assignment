#Live Link:https://bavaji12.github.io/Articulus-Surgical-Assignment/

 # Circle Rasterization and Best-Fit Circle

This Visual Studio 2013 solution contains two independent OpenGL/GLUT applications. Both use the provided Canvas framework and bundled 32-bit GLUT dependency.

## Assignment requirements

- Both programs display a centered, evenly spaced 20×20 grid of gray points.
- Problem 1 uses left-button dragging to define a non-snapped circle and highlights grid points representing its circumference.
- Problem 2 toggles point selection and draws an algebraic least-squares best-fit circle on request.
- Grid and circle calculations use logical grid coordinates; OpenGL drawing uses canvas coordinates.

## Programs and project structure

- `Assignment` builds `Assignment.exe`, the Problem 1 rasterization application. Its entry point is `Assignment/main.cpp`.
- `Assignment2` builds `Assignment2.exe`, the Problem 2 best-fit application. Its entry point is `Assignment/main_problem2.cpp`.
- `Assignment/Canvas.*` contains the shared OpenGL window, drawing helpers, and GLUT event forwarding.
- `Assignment/GridGeometry.*` maps the logical 20×20 grid to canvas pixels and back.
- `Assignment/CircleRasterizer.*` implements midpoint circle points for integer grid-space circles.
- `Assignment/CircleFit.*` implements algebraic least-squares fitting.
- `Assignment/AlgorithmTests.cpp` is a standalone standard-library test harness and is not included in either application target.

## Build requirements

- Visual Studio 2013 C++ toolset (`v120`) or a compatible installation with that toolset enabled.
- Win32/x86 build target. The supplied `glut32.lib` and `glut32.dll` are 32-bit.
- Windows OpenGL/GLU SDK libraries, which are linked by the existing GLUT headers/project settings.
- VS Code and the Microsoft C++ extension are optional; the Visual Studio projects can also be opened directly.

Open a VS2013 Developer Command Prompt, change to the directory containing `Assignment.sln`, and build either project:

```bat
msbuild .\Assignment.sln /m /t:Assignment:Build /p:Configuration=Debug /p:Platform=Win32
msbuild .\Assignment.sln /m /t:Assignment2:Build /p:Configuration=Debug /p:Platform=Win32
```

Build both projects together with:

```bat
msbuild .\Assignment.sln /m /t:Build /p:Configuration=Debug /p:Platform=Win32
```

In VS Code, choose **Launch Problem 1** or **Launch Problem 2** in Run and Debug. The launch settings add the project directory to `PATH` so the bundled GLUT DLL can be located.

To run either executable manually from the solution directory, keep the project directory on `PATH`:

```powershell
$env:PATH = "$PWD\Assignment;$env:PATH"
.\Debug\Assignment.exe
```

For Problem 2, run `.\Debug\Assignment2.exe` instead.

## Controls

### Problem 1

- Left-button down sets the exact circle center; dragging previews the circle and releasing completes it.
- A new drag clears the previous result.
- Press **C** to clear the current result; **Esc** exits.

### Problem 2

- Click near a grid point to toggle it between gray and blue. Clicks outside the point-selection threshold are ignored.
- Press **G** to fit and display the selected points' circle.
- Press **C** to clear the selections and fitted result; **Esc** exits.

## Algorithms

### Circle rasterization

Grid coordinates are integer columns and rows from 0 to 19. For an integer logical center and radius, the midpoint circle algorithm generates the eight symmetric octants and removes duplicate coordinates. For a mouse-defined circle with non-integer center or radius, the rasterizer compares logical-grid distances to the target radius, selecting the closest qualifying grid point in each angular sector. If no point qualifies, it selects the closest radial candidate. The inner and outer radii are the minimum and maximum logical distances of the selected points from the logical circle center.

### Best-fit circle

The fitter uses the algebraic equation `x² + y² + Ax + By + C = 0`, forms the 3×3 normal equations, and solves them with Gaussian elimination and partial pivoting. Inputs are centered and scaled before solving to improve numerical conditioning; the resulting center and radius are transformed back to logical grid units. Duplicate points are removed, and insufficient, collinear, non-finite, or invalid-radius results are reported rather than drawn.

### Coordinate conversion and resizing

The grid occupies 91% of the shorter canvas dimension, centered to match the assignment reference. `GridGeometry::Transform` explicitly converts between logical grid coordinates and top-origin canvas pixel coordinates. Mouse positions enter in canvas coordinates and are converted before grid-space calculations; points and circles are converted back only for drawing. On resize, the transform is recalculated while selected logical grid points and circle geometry remain unchanged.

## Standalone algorithm tests

From the solution directory in a Visual Studio Developer Command Prompt:

```bat
if not exist Debug mkdir Debug
cl /nologo /EHsc /I.\Assignment .\Assignment\AlgorithmTests.cpp .\Assignment\CircleFit.cpp .\Assignment\CircleRasterizer.cpp .\Assignment\GridGeometry.cpp /Fe:.\Debug\AlgorithmTests.exe
.\Debug\AlgorithmTests.exe
```

The harness includes the midpoint-circle radius-5 regression (28 unique points), the sample fit expected at center `(10,10)` and radius `5`, degeneracy cases, and coordinate-transform checks.

## Limitations

- The applications require the VS2013 `v120` Win32 toolchain; a 64-bit GLUT build is not compatible with the supplied dependencies.
- The graphics applications have not been built or interactively tested in an environment without MSBuild/C++ compiler.
- Optional best-fit ellipse extra credit is not implemented.

