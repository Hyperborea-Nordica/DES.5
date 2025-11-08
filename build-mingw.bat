@echo off
REM Build script for MinGW-w64 on Windows

echo Building DES CLI Utility with MinGW...

REM Set compiler flags
set CFLAGS=-Wall -Wextra -O2 -std=c99

REM Compile and link in one step
gcc %CFLAGS% -o des.exe des-cli.c DES.C IO.C CRUNCH.C GETPASS.C SETUP.C PERMUTE.C RANDBLOC.C ALPHA.C KEYSETUP.C SP.C

if errorlevel 1 (
    echo Build failed!
    exit /b 1
)

echo.
echo Build successful! Executable: des.exe
echo.
echo To test the utility, run:
echo   echo Hello World ^| des.exe -e -k "testkey"
echo.

