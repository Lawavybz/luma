@echo off
setlocal

set "INPUT_FILE=%~1"
if "%INPUT_FILE%"=="" set "INPUT_FILE=sample_input.s"

echo [1/3] Building the machine-dependent optimizer...
gcc -Wall -Wextra -std=c11 optimizer.c -o luma_machine_optimizer.exe
if errorlevel 1 exit /b %errorlevel%

echo [2/3] Optimizing x86-64 assembly from %INPUT_FILE%...
luma_machine_optimizer.exe "%INPUT_FILE%" optimized.s
if errorlevel 1 exit /b %errorlevel%

echo [3/3] Assembling and linking the optimized program...
gcc optimized.s runtime.c -o luma_optimized_program.exe
if errorlevel 1 exit /b %errorlevel%

echo Running optimized program:
luma_optimized_program.exe
if errorlevel 1 exit /b %errorlevel%
endlocal
