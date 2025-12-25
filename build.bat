@echo off
REM ============================================
REM Caesar Cipher Encryption - Build Script
REM Compile source and unit tests with GCC
REM ============================================

echo ============================================
echo Caesar Cipher - Unit Test Build
echo ============================================

REM Create build directory
if not exist build mkdir build

echo.
echo [1/4] Compiling Unity test framework...
gcc -c unity\unity.c -o build\unity.o
if errorlevel 1 (
    echo Error: Unity compilation failed!
    exit /b 1
)

echo [2/4] Compiling cipher module...
gcc -c src\caesar_cipher.c -o build\caesar_cipher.o -I src
if errorlevel 1 (
    echo Error: Cipher module compilation failed!
    exit /b 1
)

echo [3/4] Compiling and linking blackbox tests...
gcc -o build\test_blackbox.exe test\test_blackbox.c build\unity.o build\caesar_cipher.o -I .
if errorlevel 1 (
    echo Error: Blackbox test compilation failed!
    exit /b 1
)

echo [4/4] Compiling and linking whitebox tests...
gcc -o build\test_whitebox.exe test\test_whitebox.c build\unity.o build\caesar_cipher.o -I .
if errorlevel 1 (
    echo Error: Whitebox test compilation failed!
    exit /b 1
)

echo.
echo ============================================
echo Build completed successfully!
echo ============================================
echo.
echo Executables:
echo   - build\test_blackbox.exe  (Blackbox tests)
echo   - build\test_whitebox.exe  (Whitebox tests)
echo.
echo Run tests:
echo   build\test_blackbox.exe
echo   build\test_whitebox.exe
echo ============================================

REM Optional: Auto run tests
if "%1"=="run" (
    echo.
    echo ============================================
    echo Running Blackbox Tests...
    echo ============================================
    build\test_blackbox.exe
    
    echo.
    echo ============================================
    echo Running Whitebox Tests...
    echo ============================================
    build\test_whitebox.exe
)
