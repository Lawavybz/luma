@echo off
setlocal

set "INPUT_FILE=%~1"
if "%INPUT_FILE%"=="" set "INPUT_FILE=sample_input.ir"
set "OUTPUT_FILE=%~2"
if "%OUTPUT_FILE%"=="" set "OUTPUT_FILE=optimized.ir"

echo [1/2] Compiling the machine-independent IR optimizer...
gcc -Wall -Wextra optimizer.c -lm -o luma_optimizer.exe
if errorlevel 1 (
    echo Build failed during GCC compilation.
    exit /b %errorlevel%
)

echo [2/2] Optimizing %INPUT_FILE%...
luma_optimizer.exe "%INPUT_FILE%" "%OUTPUT_FILE%"
if errorlevel 1 (
    echo Optimization failed.
    exit /b %errorlevel%
)
