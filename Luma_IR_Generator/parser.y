%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "semantic.h"
#include "ir.h"

int yylex(void);
void yyerror(const char *message);
extern int yylineno;

static ASTNode *root_ast = NULL;
static int syntax_error_count = 0;

static void report_missing_semicolon(const char *context)
{
    fprintf(stderr,
            "Hint near line %d: expected ';' after %s. Check for a missing semicolon or a misplaced token.\n",
            yylineno, context);
}

static ASTNode *ast_new(const char *type, const char *value)
{
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Out of memory allocating AST node.\n");
        exit(EXIT_FAILURE);
    }
    node->type = strdup(type);
    node->value = value ? strdup(value) : NULL;
    node->children = NULL;
    node->child_count = 0;
    node->child_capacity = 0;
    return node;
}

static ASTNode *ast_take_token(const char *type, char *owned_value)
{
    ASTNode *node = ast_new(type, NULL);
    node->value = owned_value; /* Takes ownership of strdup'd text from Flex */
    return node;
}

static void ast_add(ASTNode *parent, ASTNode *child)
{
    if (!parent || !child) return;
    if (parent->child_count >= parent->child_capacity) {
        int new_cap = parent->child_capacity == 0 ? 4 : parent->child_capacity * 2;
        ASTNode **new_children = (ASTNode **)realloc(
            parent->children, sizeof(ASTNode *) * (size_t)new_cap
        );
        if (!new_children) {
            fprintf(stderr, "Out of memory expanding AST children.\n");
            exit(EXIT_FAILURE);
        }
        parent->children = new_children;
        parent->child_capacity = new_cap;
    }
    parent->children[parent->child_count++] = child;
}

static void ast_print(const ASTNode *node, int indent)
{
    if (!node) return;
    for (int i = 0; i < indent; i++) printf("  ");
    printf("%s", node->type);
    if (node->value) printf(" (%s)", node->value);
    printf("\n");
    for (int i = 0; i < node->child_count; i++) {
        ast_print(node->children[i], indent + 1);
    }
}

static void ast_free(ASTNode *node)
{
    if (!node) return;
    for (int i = 0; i < node->child_count; i++) {
        ast_free(node->children[i]);
    }
    free(node->children);
    free(node->type);
    free(node->value);
    free(node);
}
%}

%define parse.error verbose
%define parse.lac full

%union {
    char *text;
    struct ASTNode *node;
}

/* Keywords & Types */
%token KW_MAKE "make"
%token TYPE_NUM "num" TYPE_DECIMAL "decimal" TYPE_TEXT "text"
%token KW_INPUT "input" KW_OUTPUT "output" KW_MISSION "mission"
%token KW_WHENEVER "whenever" KW_OTHERWISE "otherwise" KW_REPEAT "repeat" KW_SEND "send"
%token TRUE "true" FALSE "false" INVALID "invalid token"

/* Operators & Punctuation */
%token EQUAL "==" NOT_EQUAL "!=" LESS_EQUAL "<=" GREATER_EQUAL ">=" AND "&&" OR "||"
%token PLUS "+" MINUS "-" STAR "*" SLASH "/" PERCENT "%" ASSIGN "="
%token LESS "<" GREATER ">" NOT "!"
%token LEFT_PAREN "(" RIGHT_PAREN ")" LEFT_BRACE "{" RIGHT_BRACE "}"
%token COMMA "," SEMICOLON ";"

/* Literals & Identifiers */
%token <text> IDENTIFIER "identifier"
%token <text> NUM_LITERAL "whole-number literal"
%token <text> DECIMAL_LITERAL "decimal literal"
%token <text> TEXT_LITERAL "text literal"

/* Non-terminals */
%type <node> program declaration_list declaration
%type <node> mission_decl params_opt param_list param type_spec
%type <node> statement_list statement block
%type <node> var_decl assign_stmt if_stmt repeat_stmt
%type <node> input_stmt output_stmt expression_opt send_stmt expr_stmt
%type <node> expression logic_or logic_and equality comparison
%type <node> term factor unary call arguments_opt arguments primary

/* Resolve dangling-else ambiguity cleanly */
%nonassoc LOWER_THAN_OTHERWISE
%nonassoc KW_OTHERWISE

%%

program
    : declaration_list
      {
          $$ = ast_new("Program", NULL);
          ast_add($$, $1);
          root_ast = $$;
      }
    ;

declaration_list
    : /* empty */
      { $$ = ast_new("Declarations", NULL); }
    | declaration_list declaration
      {
          ast_add($1, $2);
          $$ = $1;
      }
    ;

declaration
    : mission_decl { $$ = $1; }
    | statement    { $$ = $1; }
    ;

/* Function / Mission definition: mission num add(num a, text b) { ... } */
mission_decl
    : KW_MISSION type_spec IDENTIFIER LEFT_PAREN params_opt RIGHT_PAREN block
      {
          $$ = ast_new("MissionDecl", NULL);
          ast_add($$, $2); /* Return type */
          ast_add($$, ast_take_token("Identifier", $3));
          ast_add($$, $5);
          ast_add($$, $7);
      }
    ;

params_opt
    : /* empty */ { $$ = ast_new("Parameters", NULL); }
    | param_list  { $$ = $1; }
    ;

param_list
    : param
      {
          $$ = ast_new("Parameters", NULL);
          ast_add($$, $1);
      }
    | param_list COMMA param
      {
          ast_add($1, $3);
          $$ = $1;
      }
    ;

param
    : type_spec IDENTIFIER
      {
          $$ = ast_new("Parameter", NULL);
          ast_add($$, $1);
          ast_add($$, ast_take_token("Identifier", $2));
      }
    ;

type_spec
    : TYPE_NUM     { $$ = ast_new("Type", "num"); }
    | TYPE_DECIMAL { $$ = ast_new("Type", "decimal"); }
    | TYPE_TEXT    { $$ = ast_new("Type", "text"); }
    ;

block
    : LEFT_BRACE statement_list RIGHT_BRACE
      {
          $$ = ast_new("Block", NULL);
          ast_add($$, $2);
      }
    ;

statement_list
    : /* empty */
      { $$ = ast_new("Statements", NULL); }
    | statement_list statement
      {
          ast_add($1, $2);
          $$ = $1;
      }
    ;

statement
    : var_decl    { $$ = $1; }
    | assign_stmt { $$ = $1; }
    | if_stmt     { $$ = $1; }
    | repeat_stmt { $$ = $1; }
    | input_stmt  { $$ = $1; }
    | output_stmt { $$ = $1; }
    | send_stmt   { $$ = $1; }
    | expr_stmt   { $$ = $1; }
    | block       { $$ = $1; }
    ;

/* Variable declaration: make num x = 10; or make text name; */
var_decl
    : KW_MAKE type_spec IDENTIFIER ASSIGN expression SEMICOLON
      {
          $$ = ast_new("VarDecl", NULL);
          ast_add($$, $2);
          ast_add($$, ast_take_token("Identifier", $3));
          ast_add($$, $5);
      }
    | KW_MAKE type_spec IDENTIFIER SEMICOLON
      {
          $$ = ast_new("VarDecl", NULL);
          ast_add($$, $2);
          ast_add($$, ast_take_token("Identifier", $3));
      }
    | KW_MAKE type_spec IDENTIFIER ASSIGN expression error
      {
          report_missing_semicolon("variable declaration");
          $$ = ast_new("VarDecl", NULL);
          ast_add($$, $2);
          ast_add($$, ast_take_token("Identifier", $3));
          ast_add($$, $5);
          yyerrok;
      }
    | KW_MAKE type_spec IDENTIFIER error
      {
          report_missing_semicolon("variable declaration");
          $$ = ast_new("VarDecl", NULL);
          ast_add($$, $2);
          ast_add($$, ast_take_token("Identifier", $3));
          yyerrok;
      }
    ;

/* Assignment: x = x + 1; */
assign_stmt
    : IDENTIFIER ASSIGN expression SEMICOLON
      {
          $$ = ast_new("Assign", NULL);
          ast_add($$, ast_take_token("Identifier", $1));
          ast_add($$, $3);
      }
    | IDENTIFIER ASSIGN expression error
      {
          report_missing_semicolon("assignment");
          $$ = ast_new("Assign", NULL);
          ast_add($$, ast_take_token("Identifier", $1));
          ast_add($$, $3);
          yyerrok;
      }
    ;

/* Conditional: whenever (cond) { ... } otherwise { ... } */
if_stmt
    : KW_WHENEVER LEFT_PAREN expression RIGHT_PAREN statement %prec LOWER_THAN_OTHERWISE
      {
          $$ = ast_new("Whenever", NULL);
          ast_add($$, $3);
          ast_add($$, $5);
      }
    | KW_WHENEVER LEFT_PAREN expression RIGHT_PAREN statement KW_OTHERWISE statement
      {
          $$ = ast_new("WheneverOtherwise", NULL);
          ast_add($$, $3);
          ast_add($$, $5);
          ast_add($$, $7);
      }
    ;

/* Loop: repeat (cond) { ... } */
repeat_stmt
    : KW_REPEAT LEFT_PAREN expression RIGHT_PAREN statement
      {
          $$ = ast_new("Repeat", NULL);
          ast_add($$, $3);
          ast_add($$, $5);
      }
    ;

/* I/O & Return statements */
input_stmt
    : KW_INPUT LEFT_PAREN IDENTIFIER RIGHT_PAREN SEMICOLON
      {
          $$ = ast_new("Input", NULL);
          ast_add($$, ast_take_token("Identifier", $3));
      }
    | KW_INPUT LEFT_PAREN IDENTIFIER RIGHT_PAREN error
      {
          report_missing_semicolon("input statement");
          $$ = ast_new("Input", NULL);
          ast_add($$, ast_take_token("Identifier", $3));
          yyerrok;
      }
    ;

output_stmt
    : KW_OUTPUT LEFT_PAREN expression_opt RIGHT_PAREN SEMICOLON
      {
          $$ = ast_new("Output", NULL);
          if ($3 != NULL) ast_add($$, $3);
      }
    | KW_OUTPUT LEFT_PAREN expression_opt RIGHT_PAREN error
      {
          report_missing_semicolon("output statement");
          $$ = ast_new("Output", NULL);
          if ($3 != NULL) ast_add($$, $3);
          yyerrok;
      }
    ;

expression_opt
    : /* empty */ { $$ = NULL; }
    | expression { $$ = $1; }
    ;

send_stmt
    : KW_SEND expression SEMICOLON
      {
          $$ = ast_new("Send", NULL);
          ast_add($$, $2);
      }
    | KW_SEND expression error
      {
          report_missing_semicolon("send statement");
          $$ = ast_new("Send", NULL);
          ast_add($$, $2);
          yyerrok;
      }
    | KW_SEND SEMICOLON
      {
          $$ = ast_new("Send", NULL);
      }
    | KW_SEND error
      {
          report_missing_semicolon("send statement");
          $$ = ast_new("Send", NULL);
          yyerrok;
      }
    ;

expr_stmt
    : expression SEMICOLON
      {
          $$ = ast_new("ExprStmt", NULL);
          ast_add($$, $1);
      }
    | expression error
      {
          report_missing_semicolon("expression statement");
          $$ = ast_new("ExprStmt", NULL);
          ast_add($$, $1);
          yyerrok;
      }
    ;

/* Expression precedence hierarchy leading down to your existing factor rule */
expression
    : logic_or { $$ = $1; }
    ;

logic_or
    : logic_and { $$ = $1; }
    | logic_or OR logic_and
      {
          $$ = ast_new("Or", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    ;

logic_and
    : equality { $$ = $1; }
    | logic_and AND equality
      {
          $$ = ast_new("And", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    ;

equality
    : comparison { $$ = $1; }
    | equality EQUAL comparison
      {
          $$ = ast_new("Equal", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    | equality NOT_EQUAL comparison
      {
          $$ = ast_new("NotEqual", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    ;

comparison
    : term { $$ = $1; }
    | comparison LESS term
      {
          $$ = ast_new("Less", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    | comparison LESS_EQUAL term
      {
          $$ = ast_new("LessEqual", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    | comparison GREATER term
      {
          $$ = ast_new("Greater", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    | comparison GREATER_EQUAL term
      {
          $$ = ast_new("GreaterEqual", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    ;

term
    : factor { $$ = $1; }
    | term PLUS factor
      {
          $$ = ast_new("Add", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    | term MINUS factor
      {
          $$ = ast_new("Subtract", NULL);
          ast_add($$, $1);
          ast_add($$, $3);
      }
    ;

factor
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
    : /* empty */ { $$ = ast_new("Arguments", NULL); }
    | arguments   { $$ = $1; }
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
    ++syntax_error_count;
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, message);
}

int main(void)
{
    int status;
    /* Remove stale IR so a failed parse cannot leave old output looking current. */
    remove("intermediate.ir");
    status = yyparse();
    if (status == 0 && root_ast != NULL) {
        if (syntax_error_count == 0) {
            puts("Syntax tree:");
            ast_print(root_ast, 0);
            puts("");
            status = semantic_analyze(root_ast);
            if (status == 0) {
                FILE *ir_file = fopen("intermediate.ir", "w");
                if (ir_file == NULL) {
                    perror("Could not create intermediate.ir");
                    status = 1;
                } else {
                    if (ir_generate(root_ast, ir_file) != 0) {
                        fprintf(stderr, "Failed while writing intermediate.ir.\n");
                        status = 1;
                    } else {
                        puts("Intermediate code written to intermediate.ir");
                    }
                    fclose(ir_file);
                }
            }
        } else {
            status = 1;
        }
        ast_free(root_ast);
    }
    return status;
}
