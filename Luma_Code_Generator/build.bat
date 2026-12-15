@echo off
setlocal

set "INPUT_FILE=%~1"
if "%INPUT_FILE%"=="" set "INPUT_FILE=sample_input.ir"

echo [1/3] Building the Luma code generator...
gcc -Wall -Wextra -std=c11 codegen.c -o luma_codegen.exe
if errorlevel 1 exit /b %errorlevel%

echo [2/3] Generating x86-64 Windows assembly from %INPUT_FILE%...
luma_codegen.exe "%INPUT_FILE%" program.s
if errorlevel 1 exit /b %errorlevel%

echo [3/3] Assembling and linking the program...
gcc program.s runtime.c -o luma_program.exe
if errorlevel 1 exit /b %errorlevel%

echo Running generated program:
luma_program.exe
if errorlevel 1 exit /b %errorlevel%
endlocal
