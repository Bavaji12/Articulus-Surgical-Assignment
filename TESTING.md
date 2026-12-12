# Testing report

No test is marked as a successful C++ application or algorithm test unless that executable was actually run.

| Test | Expected result | Actual result | Status | Notes |
|---|---|---|---|---|
| Win32 Debug build: Problem 1 | `Assignment.exe` builds | MSBuild command is unavailable on this machine | Not run | Build could not start; no C++ compiler/MSBuild detected. |
| Win32 Debug build: Problem 2 | `Assignment2.exe` builds | MSBuild command is unavailable on this machine | Not run | Build could not start; no C++ compiler/MSBuild detected. |
| Midpoint circle, center `(10,10)`, radius `5` | 28 unique integer points | C++ test harness added; not executed | Not run | Requires a C++ compiler. |
| Midpoint circle, radius `0` | One unique center point | C++ test harness added; not executed | Not run | Requires a C++ compiler. |
| Python reference-loop check for midpoint radii `5` and `0` | 28 unique points and one center point | The translated loop produced 28 unique points and one center point | Passed (model only) | Does not execute or compile the C++ implementation. |
| Circle-fit sample points | Center `(10,10)`, radius `5` | C++ test harness added; not executed | Not run | Requires a C++ compiler. |
| Insufficient and collinear fit inputs | Clear failure result; no invalid circle | C++ test harness added; not executed | Not run | Requires a C++ compiler. |
| Duplicate and non-finite fit inputs | Duplicate observations handled; non-finite input rejected | C++ test harness added; not executed | Not run | Requires a C++ compiler. |
| Grid/canvas conversion and resize | Logical coordinates round-trip and remain stable | Python geometry sanity check passed for 400×400, 512×512, and 800×600 transform models | Passed (model check) | Checks transform math, not a compiled C++ application. |
| Project/filter XML and VS Code JSON | Files parse successfully | Parsed successfully | Passed | Static configuration validation only. |
| Mouse selection, dragging, fitting, clearing, and window resizing | Expected visual behavior with no stale state | Not run | Not run | Requires building and launching the GLUT applications. |

## Required local verification

Use the build commands in `README.md` from a VS2013 Developer Command Prompt. Then run both executables and the standalone `AlgorithmTests.exe` harness. The GUI interactions and the C++ algorithm harness remain unverified until run with a compatible compiler and Windows graphics environment.

