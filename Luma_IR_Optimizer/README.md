# Luma machine-independent IR optimizer

This folder contains the next compiler stage after the intermediate-code generator. The optimizer reads three-address IR text; it does not need the original Luma source, Flex lexer, Bison parser, or semantic analyzer.

## Build and run

Run the included sample through the optimizer:

```bat
build.bat
```

By default, it reads `sample_input.ir` and writes `optimized.ir`. To optimize the output from the previous stage, run this from the optimizer folder:

```bat
build.bat ..\Luma_IR_Generator\intermediate.ir optimized.ir
```

The only required tool is GCC. `build.bat` compiles `optimizer.c` and then runs it on the input file.

## Optimizations in this first version

- Constant propagation within straight-line code, such as replacing a variable known to equal `20` with `20`.
- Constant folding for numeric arithmetic and comparisons, boolean operations, and equality checks.
- Simple algebraic rules such as `x + 0 → x`, `x * 1 → x`, and `x * 0 → 0`.
- Branch simplification: `ifFalse true goto L` is removed, and `ifFalse false goto L` becomes `goto L`.
- Constant knowledge is cleared at labels, branches, jumps, function boundaries, reads, and calls so values are not propagated across uncertain control flow or side effects.

The optimizer preserves function, parameter, input, output, and return instructions. It currently performs local constant-based optimizations; it does not yet remove dead code or analyze values across control-flow joins. These are machine-independent transformations because they do not depend on a target CPU or register set.
