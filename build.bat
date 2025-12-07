@echo off
echo Building BLP to PNG Converter...

if not exist build mkdir build
cd build

cmake .. -G "Visual Studio 17 2022"
if errorlevel 1 (
    echo CMake configuration failed!
    cd ..
    exit /b 1
)

cmake --build . --config Release
if errorlevel 1 (
    echo Build failed!
    cd ..
    exit /b 1
)

echo.
echo Build complete! Executable is in build\Release\blptopng.exe
cd ..
