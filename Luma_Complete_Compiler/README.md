# Luma Complete Compiler

This folder connects Luma's compiler stages into one Windows build. Run `build.bat` to compile and run `sample.luma`, or pass a different source file:

```bat
build.bat path\to\program.luma
```

The pipeline is:

```text
Luma source -> Flex lexer -> Bison parser -> semantic analysis
            -> IR generation -> machine-independent IR optimizer
            -> x86-64 Windows assembly generation -> assembly optimizer
            -> GCC assembler/linker -> executable run
```

## Requirements

The Windows command prompt must be able to find `win_bison`, `win_flex`, and `gcc` on `PATH`. The backend targets x86-64 Windows and uses GCC/MinGW.

## Files

- `lexer.l`, `parser.y`: scanner and grammar/parser.
- `semantic.c`, `semantic.h`, `ast.h`: AST and semantic checks.
- `ir.c`, `ir.h`: three-address intermediate code generation.
- `optimizer.c`: machine-independent IR optimizer.
- `codegen.c`: IR to x86-64 Windows assembly.
- `machine_optimizer.c`: target assembly peephole optimizer.
- `runtime.c`: output, text concatenation, newline, and integer input helpers.
- `sample.luma`: sample program.

The build leaves intermediate files (`intermediate.ir`, `optimized.ir`, `program.s`, and `optimized.s`) so the output of each stage can be inspected. Generated executables are build products.

## Current backend scope

The backend supports `num` integer variables, integer arithmetic and comparisons, boolean literals, integer input, up to four function parameters, user function calls, text literals and concatenation, `output(...)`, and blank-line `output()`. Decimal code generation and some other language constructs are not implemented yet. Unsupported IR stops with a clear code generation error instead of producing a misleading executable.
