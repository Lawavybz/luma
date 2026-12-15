# Luma syntax analyzer

This Flex and Bison project parses Luma source code and prints an abstract syntax tree (AST). Flex recognizes tokens; Bison checks whether those tokens follow the grammar in `parser.y`.

## Build

Run these commands from this folder in Command Prompt or a compatible shell with Flex, Bison, and GCC available:

```bat
bison -d -o parser.tab.c parser.y
flex -o lex.yy.c lexer.l
gcc parser.tab.c lex.yy.c -o luma_parser.exe
```

Bison must run first because it creates `parser.tab.h`, which the Flex scanner includes.

## Run

```bat
luma_parser.exe < sample.luma
```

## Current syntax

- Declarations use `make`, followed by a type: `make num total = 42;`.
- Output uses parentheses. It accepts an expression, text in double quotes, or no value: `output(total);`, `output("Hello");`, and `output();`.
- Missions now include a return type before the name. Parameters each include a type and a name: `mission num add(num x, num y) { send x + y; }`.
- To call a mission, use its name with parentheses: `add(20, 22)`.
- Text values must be inside double quotes, for example `"Welcome"`.

The parser checks the grammar and builds an AST. This syntax update does not yet check whether a mission's `send` value matches its declared return type; that is a semantic-analysis rule.
