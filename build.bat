@echo off
REM Universal build script - tries both GCC and MSVC

echo.
echo ======================================
echo DES CLI Utility - Build Script
echo ======================================
echo.

REM Check for GCC (MinGW)
where gcc >nul 2>&1
if %errorlevel% == 0 (
    echo Found GCC - Building with MinGW...
    echo.
    call build-mingw.bat
    goto :done
)

REM Check for MSVC
where cl >nul 2>&1
if %errorlevel% == 0 (
    echo Found MSVC - Building with Visual C++...
    echo.
    call build-msvc.bat
    goto :done
)

REM No compiler found
echo ERROR: No compiler found!
echo.
echo Please install one of the following:
echo   1. MinGW-w64: https://www.mingw-w64.org/
echo   2. Visual Studio Build Tools: https://visualstudio.microsoft.com/downloads/
echo.
echo After installation, make sure the compiler is in your PATH.
echo.
exit /b 1

:done
echo.
echo Build process completed.
echo.

