@echo off
REM Test script for DES CLI utility

echo.
echo ======================================
echo DES CLI Utility - Test Script
echo ======================================
echo.

if not exist des.exe (
    echo ERROR: des.exe not found!
    echo Please run build.bat first.
    echo.
    exit /b 1
)

echo Test 1: Basic encryption and decryption
echo ----------------------------------------
echo Testing with string "Hello, DES World!"
echo.

echo Hello, DES World! > test_input.txt

echo Encrypting...
des.exe -e -i test_input.txt -o test_encrypted.des -k "TestKey123"
if errorlevel 1 (
    echo ERROR: Encryption failed!
    goto cleanup
)
echo Encryption successful.

echo Decrypting...
des.exe -d -i test_encrypted.des -o test_output.txt -k "TestKey123"
if errorlevel 1 (
    echo ERROR: Decryption failed!
    goto cleanup
)
echo Decryption successful.

echo.
echo Original content:
type test_input.txt
echo.
echo Decrypted content:
type test_output.txt
echo.

fc /b test_input.txt test_output.txt >nul
if errorlevel 1 (
    echo FAILED: Decrypted content doesn't match original!
) else (
    echo SUCCESS: Files match perfectly!
)

echo.
echo Test 2: Printable mode
echo ----------------------------------------
echo.

echo Encrypting in printable mode...
des.exe -e -p -i test_input.txt -o test_printable.txt -k "TestKey123"
echo Encrypted file (printable):
type test_printable.txt
echo.

echo Decrypting printable format...
des.exe -d -p -i test_printable.txt -o test_output2.txt -k "TestKey123"

fc /b test_input.txt test_output2.txt >nul
if errorlevel 1 (
    echo FAILED: Printable mode test failed!
) else (
    echo SUCCESS: Printable mode works!
)

echo.
echo Test 3: Pipe operations
echo ----------------------------------------
echo.

echo Testing encryption/decryption through pipes...
echo Secret Message | des.exe -e -k "PipeTest" > test_pipe.des
des.exe -d -k "PipeTest" < test_pipe.des > test_pipe_out.txt
type test_pipe_out.txt
echo.

echo.
echo Test 4: Wrong key detection
echo ----------------------------------------
echo.

echo Testing with wrong decryption key (should fail)...
des.exe -d -i test_encrypted.des -o test_wrong.txt -k "WrongKey456" 2>nul
if errorlevel 1 (
    echo EXPECTED: Decryption failed with wrong key (this is correct behavior^)
) else (
    echo WARNING: Decryption should have failed with wrong key!
)

:cleanup
echo.
echo Cleaning up test files...
del test_input.txt test_encrypted.des test_output.txt test_printable.txt test_output2.txt test_pipe.des test_pipe_out.txt test_wrong.txt 2>nul

echo.
echo ======================================
echo All tests completed!
echo ======================================
echo.

