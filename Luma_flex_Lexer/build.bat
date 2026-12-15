@echo off
setlocal
set "BISON_PKGDATADIR="

set "LEX_FILE="
for %%F in (*.l) do set "LEX_FILE=%%F"

if "%LEX_FILE%"=="" (
    echo Error: No .l Flex source file found in this folder.
    exit /b 1
)

set "INPUT_FILE=%~1"
if "%INPUT_FILE%"=="" set "INPUT_FILE=sample.luma"

echo [1/3] Generating scanner from %LEX_FILE% with win_flex...
win_flex -o lex.yy.c "%LEX_FILE%"
if errorlevel 1 (
    echo Build failed during Flex step.
    exit /b %errorlevel%
)

echo [2/3] Compiling luma_lexer.exe with gcc...
gcc lex.yy.c -o luma_lexer.exe
if errorlevel 1 (
    echo Build failed during GCC compilation.
    exit /b %errorlevel%
)

echo [3/3] Running luma_lexer.exe on %INPUT_FILE%...
echo ----------------------------------------
luma_lexer.exe < "%INPUT_FILE%"
echo ----------------------------------------