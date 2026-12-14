    : unary { $$ = $1; }
    | factor STAR unary
      {
          $$ = ast_new("Multiply", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    | factor SLASH unary
      {
          $$ = ast_new("Divide", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    | factor PERCENT unary
      {
          $$ = ast_new("Remainder", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    ;

unary
    : call { $$ = $1; }
    | NOT unary
      {
          $$ = ast_new("Not", NULL);
          ast_add($$, $2);
      }
    | MINUS unary
      {
          $$ = ast_new("Negate", NULL);
          ast_add($$, $2);
      }
    ;

call
    : primary { $$ = $1; }
    | call LEFT_PAREN arguments_opt RIGHT_PAREN
      {
          $$ = ast_new("Call", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    ;

arguments_opt
    : %empty    { $$ = ast_new("Arguments", NULL); }
    | arguments { $$ = $1; }
    ;

arguments
    : expression
      {
          $$ = ast_new("Arguments", NULL);
          ast_add($$, $1);
      }
    | arguments COMMA expression
      {
          ast_add($1, $3);
          $$ = $1;
      }
    ;

primary
    : IDENTIFIER
      { $$ = ast_take_token("Identifier", $1); }
    | NUM_LITERAL
      { $$ = ast_take_token("NumberLiteral", $1); }
    | DECIMAL_LITERAL
      { $$ = ast_take_token("DecimalLiteral", $1); }
    | TEXT_LITERAL
      { $$ = ast_take_token("TextLiteral", $1); }
    | TRUE
      { $$ = ast_new("BooleanLiteral", "true"); }
    | FALSE
      { $$ = ast_new("BooleanLiteral", "false"); }
    | LEFT_PAREN expression RIGHT_PAREN
      {
          $$ = ast_new("Grouping", NULL);
          ast_add($$, $2);
      }
    ;

%%

void yyerror(const char *message)
{
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, message);
}

int main(void)
{
    return yyparse();
}
