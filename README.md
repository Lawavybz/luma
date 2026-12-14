# Luma Flex Lexer

This folder contains the first Luma compiler stage: a Flex scanner that reads source from standard input and writes a token stream to standard output. Whitespace and comments are skipped. Lexical errors are reported to standard error and cause a nonzero exit status.

## Build and run

Use an MSYS2 UCRT64 shell or another POSIX-compatible shell with Flex and GCC on `PATH`:

```sh
flex -o lexer.c lexer.l
gcc -std=c11 -Wall -Wextra -o luma-lexer lexer.c
```

```sh
./luma-lexer < sample.luma
```

The output columns are source line, token name, and lexeme. Backslashes and tabs inside lexemes are escaped in the output so each token stays on one row.

## Current lexical rules

- Identifiers start with an ASCII letter or underscore, followed by ASCII letters, digits, or underscores.
- `num` values are digit sequences such as `20`; `decimal` values require digits on both sides of the decimal point, such as `1.72`.
- Text literals use double quotes, cannot contain raw newlines, and may contain backslash escapes.
- `//` line comments and non-nested `/* ... */` block comments are ignored.
- The scanner recognizes the current Luma keywords, boolean literals, operators, and separators from the language specification.

This scanner prints token names as its output. When the parser is added, these actions can be changed to return token constants to the parser.
