# Luma semantic analyzer

This project runs the Luma compiler front end in order: Flex turns source text into tokens, Bison checks the grammar and builds an abstract syntax tree (AST), and `semantic.c` checks the AST for meaning. A syntax-valid program can still fail semantic checks.

## Build and run

In Command Prompt, run:

```bat
build.bat
```

The script generates the parser and scanner, compiles them with `semantic.c`, and runs `sample.luma`. To analyze another source file, pass its name:

```bat
build.bat another_program.luma
```

The required tools are `win_bison`, `win_flex`, and `gcc`, available on `PATH`.

## Initial semantic rules

- Variables must be declared before use and initialized before reading. A declaration initializer, assignment, or `input(name);` initializes a variable.
- A name cannot be declared twice in one scope. Nested blocks may declare a variable that shadows an outer variable.
- `num` values can be promoted to `decimal`; `decimal` cannot be assigned to `num`. `text` accepts text values.
- `+` supports numeric addition or text concatenation. `-` and `*` require numbers; `/` produces a decimal; `%` requires two `num` values.
- Ordering comparisons require numeric values. Equality requires compatible types. Logical operators and `whenever`/`repeat` conditions require boolean expressions.
- Mission names and argument counts are checked. Each argument must be assignable to the corresponding typed parameter.
- Each mission must contain a `send` statement, and every `send` value must match the declared result type (`num`, `decimal`, or `text`). A `num` result may be promoted to a declared `decimal` result.
- `output()` is allowed with no value; `output(expression);` accepts any expression.

The analyzer checks that a mission has at least one `send` and checks every `send` it sees. It does not yet prove that every possible execution path returns a value. Diagnostics currently identify the name and type involved but do not include AST source line numbers.
