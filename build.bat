@echo off
REM Builds the program, the dataset generator and the test runner.
REM Works from anywhere (double-click, cmd or PowerShell): it first moves to its own folder.
cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo ERROR: g++ was not found. Install MinGW g++ and add its bin folder to PATH.
    pause
    exit /b 1
)

echo Compiling registration.exe ...
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o registration.exe || goto :failed
echo Compiling generator.exe ...
g++ -std=c++17 -Wall -Wextra data/generator.cpp -o generator.exe || goto :failed
echo Compiling run_tests.exe ...
g++ -std=c++17 -Wall -Wextra -static -Iinclude src/tests/test_runner.cpp src/Course.cpp src/CourseGraph.cpp src/Student.cpp src/RegistrationSystem.cpp src/CatalogManager.cpp src/Persistence.cpp src/InputUtils.cpp -o run_tests.exe || goto :failed

echo.
echo Build complete: registration.exe, generator.exe, run_tests.exe
pause
exit /b 0

:failed
echo.
echo BUILD FAILED - see the errors above.
pause
exit /b 1
