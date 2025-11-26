@echo off
REM Simple Image Manipulator - Quick Run Script
REM This script runs the image manipulator from the project root directory

echo.
echo ========================================
echo   Simple Image Manipulator
echo ========================================
echo.

REM Check if executable exists
if not exist "build\Release\simple_image_manipulator.exe" (
    echo ERROR: Executable not found!
    echo Please build the project first:
    echo   cmake -B build -G "Visual Studio 17 2022"
    echo   cmake --build build --config Release
    echo.
    pause
    exit /b 1
)

REM Check if input directory exists
if not exist "input" (
    echo WARNING: Input directory does not exist.
    echo Creating input directory...
    mkdir input
    echo.
    echo Please add some image files to the 'input' folder and run again.
    echo.
    pause
    exit /b 0
)

REM Run the program
.\build\Release\simple_image_manipulator.exe

echo.
echo ========================================
echo.
pause
