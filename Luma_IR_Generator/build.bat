@echo off
setlocal
set "BISON_PKGDATADIR="

set "INPUT_FILE=%~1"
if "%INPUT_FILE%"=="" set "INPUT_FILE=sample.luma"

echo [1/4] Generating parser with win_bison...
win_bison -d -o parser.tab.c parser.y
if errorlevel 1 (
    echo Build failed during Bison step.
    exit /b %errorlevel%
)

echo [2/4] Generating scanner with win_flex...
win_flex -o lex.yy.c lexer.l
if errorlevel 1 (
    echo Build failed during Flex step.
    exit /b %errorlevel%
)

echo [3/4] Compiling luma_parser.exe with semantic analysis and IR generation...
gcc parser.tab.c lex.yy.c semantic.c ir.c -o luma_parser.exe
if errorlevel 1 (
    echo Build failed during GCC compilation.
    exit /b %errorlevel%
)

echo [4/4] Running luma_parser.exe on %INPUT_FILE%...
echo ----------------------------------------
luma_parser.exe < "%INPUT_FILE%"
echo ----------------------------------------
echo Intermediate code is saved in intermediate.ir.
