# Luma intermediate-code generator

This is compiler stage 4. It takes the AST produced by Bison, but only after semantic analysis succeeds, and writes machine-independent three-address code to `intermediate.ir`. The output uses temporary values (`t1`, `t2`, …) and labels (`L1`, `L2`, …); it does not contain instructions for a particular CPU.

## Build and run

Run `build.bat` from this folder. It generates the Bison parser and Flex scanner, compiles the front end plus the semantic and IR modules, then processes `sample.luma` by default:

```bat
build.bat
```

To use another source file:

```bat
build.bat another_program.luma
```

The build requires `win_bison`, `win_flex`, and `gcc` on `PATH`. Bison runs first because its generated `parser.tab.h` supplies token definitions to the Flex scanner.

## Example

For a function such as:

```text
mission num add(num x, num y) {
    send x + y;
}
```

the generator emits instructions along these lines:

```text
function num add
paramdecl num x$v1
paramdecl num y$v2
t1 = x$v1 + y$v2
return t1
end function add
```

The sample source exercises declarations, a typed mission call, text output, and an empty `output();` statement. The generator also lowers conditionals and loops into conditional branches and labels, and input/output into `read`/`print` instructions. Variable names receive unique IR names so nested scopes can reuse a source name safely.

This is a readable starter IR for the next optimization stage. It is not machine code, and logical operations are emitted as direct IR operators rather than short-circuit branches.
