# Luma Machine-Dependent Code Optimizer

This stage optimizes the target-specific x86-64 Windows assembly emitted by the Luma code generator. It performs small peephole optimizations that preserve program behavior:

- removes `mov register, register` self-moves;
- removes an unconditional `jmp label` when the next meaningful line is that label;
- removes `nop` instructions.

It preserves other instructions and assembly directives. This is intentionally a small educational optimizer; it does not perform register allocation or broad instruction scheduling.

## Build and run

Run from Command Prompt in this folder:

```bat
build.bat
```

Or supply an assembly file from the code generator:

```bat
build.bat ..\Luma_Code_Generator\program.s
```

The bundled `sample_input.s` is based on the generated numeric example and includes a few harmless redundant instructions so you can see the optimizer remove them.

The stage creates `luma_machine_optimizer.exe`, `optimized.s`, and `luma_optimized_program.exe`, then runs the executable. `runtime.c` provides the output and input functions referenced by generated assembly.

## Pipeline position

```text
IR optimizer -> x86-64 code generator -> program.s
             -> this machine-dependent optimizer -> optimized.s
             -> GCC assembler/linker -> Windows executable
```
