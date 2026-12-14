# Luma syntax analyzer with Flex and Bison

This stage connects the Luma scanner to a Bison parser. Flex returns token codes to Bison. Bison checks the token sequence against the grammar in `parser.y`; if the program is valid, the parser prints an abstract syntax tree (AST). If a token sequence does not fit the grammar, it reports a syntax error.

## Build

Run these commands in Command Prompt or a compatible shell where Flex, Bison, and GCC are available:

```bat
bison -d -o parser.tab.c parser.y
flex -o lexer.yy.c lexer.l
gcc -std=c11 -Wall -Wextra -o luma-parser.exe parser.tab.c lexer.yy.c
```

Run the sample program through the parser:

```bat
luma-parser.exe < sample.luma
```

The Bison command must run first because it creates `parser.tab.h`, which the Flex scanner includes.

## Grammar supported

- Variable declarations: `make num score = 10;`, `make decimal ratio = 1.5;`, `make text title = "Luma";`
- Input and output statements: `input score;` and `output score + 1;`
- Functions, parameters, blocks, conditionals, loops, and return statements using the reserved words in the language specification
- Assignments, function calls, grouping, unary operators, arithmetic, comparisons, and logical operators

The parser constructs the tree only after the input is syntactically valid. Type compatibility, whether a variable was declared, and whether a function exists are semantic checks for a later compiler stage.
