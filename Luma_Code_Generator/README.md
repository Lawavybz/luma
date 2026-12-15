# Luma Code Generator

This is Luma's target-dependent code generation stage. It translates the optimizer's three-address IR into GNU assembler syntax for **x86-64 Windows (MinGW GCC)**, then GCC assembles and links it with a small runtime.

## Build and run

Open Command Prompt in this folder and run:

```bat
build.bat
```

To generate and run code from another IR file:

```bat
build.bat path\to\optimized.ir
```

The build creates `luma_codegen.exe`, `program.s`, and `luma_program.exe`. `program.s` is the machine-specific assembly output. The build runs the resulting executable at the end.

## Current backend support

The first backend supports integer `num` variables, integer literals, assignments, `+`, `-`, `*`, `/`, `%`, comparisons, labels, `goto`, `ifFalse`, numeric `print`, newline `print`, and integer `read`. It uses stack slots for variables and follows the Windows x64 calling convention when calling runtime helpers.

Text/decimal values and user-defined function calls are not implemented in this first backend yet. The IR generator currently produces function and text instructions, so use a numeric-only IR program until those backend features are added. Unsupported IR is reported with its line number instead of silently generating incorrect code.

## Pipeline

```text
Luma source -> lexer/parser/semantic analysis -> IR generator -> IR optimizer
            -> this code generator -> program.s -> GCC assembler/linker -> Windows executable
```

For an end-to-end pipeline, first generate and optimize IR using the earlier stage folders, then pass the optimized IR file to `build.bat` here.
