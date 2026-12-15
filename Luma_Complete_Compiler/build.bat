@echo off
setlocal
set "BISON_PKGDATADIR="
set "INPUT_FILE=%~1"
if "%INPUT_FILE%"=="" set "INPUT_FILE=sample.luma"

echo [1/8] Generating parser with win_bison...
win_bison -d -o parser.tab.c parser.y
if errorlevel 1 goto failed

echo [2/8] Generating scanner with win_flex...
win_flex -o lex.yy.c lexer.l
if errorlevel 1 goto failed

echo [3/8] Compiling front end...
gcc -Wall -Wextra parser.tab.c lex.yy.c semantic.c ir.c -o luma_frontend.exe
if errorlevel 1 goto failed

echo [4/8] Parsing and checking %INPUT_FILE%...
luma_frontend.exe < "%INPUT_FILE%"
if errorlevel 1 goto failed
if not exist intermediate.ir (
    echo Build failed: the front end did not produce intermediate.ir.
    goto failed
)

echo [5/8] Optimizing intermediate code...
gcc -Wall -Wextra -std=c11 optimizer.c -o luma_ir_optimizer.exe
if errorlevel 1 goto failed
luma_ir_optimizer.exe intermediate.ir optimized.ir
if errorlevel 1 goto failed

echo [6/8] Generating x86-64 Windows assembly...
gcc -Wall -Wextra -std=c11 codegen.c -o luma_codegen.exe
if errorlevel 1 goto failed
luma_codegen.exe optimized.ir program.s
if errorlevel 1 goto failed

echo [7/8] Optimizing target assembly and linking executable...
gcc -Wall -Wextra -std=c11 machine_optimizer.c -o luma_machine_optimizer.exe
if errorlevel 1 goto failed
luma_machine_optimizer.exe program.s optimized.s
if errorlevel 1 goto failed
gcc optimized.s runtime.c -o luma_program.exe
if errorlevel 1 goto failed

echo [8/8] Running Luma program...
echo ----------------------------------------
luma_program.exe
if errorlevel 1 goto failed
echo.
echo Build and run completed successfully.
pause
exit /b 0

:failed
echo.
echo Build stopped because a previous stage failed.
pause
exit /b 1
