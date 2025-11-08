@echo off
REM Build script for Microsoft Visual C++ (MSVC)
REM Requires Visual Studio Build Tools or Visual Studio installed

echo Building DES CLI Utility with MSVC...

REM Set compiler flags
set CFLAGS=/O2 /W3 /D_CRT_SECURE_NO_WARNINGS /nologo

REM Compile all source files
cl %CFLAGS% /c des-cli.c DES.C IO.C CRUNCH.C GETPASS.C SETUP.C PERMUTE.C RANDBLOC.C ALPHA.C KEYSETUP.C SP.C

if errorlevel 1 (
    echo Compilation failed!
    exit /b 1
)

REM Link the executable
cl %CFLAGS% /Fe:des.exe des-cli.obj DES.obj IO.obj CRUNCH.obj GETPASS.obj SETUP.obj PERMUTE.obj RANDBLOC.obj ALPHA.obj KEYSETUP.obj SP.obj

if errorlevel 1 (
    echo Linking failed!
    exit /b 1
)

REM Clean up object files
del *.obj

echo.
echo Build successful! Executable: des.exe
echo.
echo To test the utility, run:
echo   echo Hello World ^| des.exe -e -k "testkey"
echo.

