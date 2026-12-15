%option noyywrap yylineno nodefault
%x BLOCK_COMMENT_STATE

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

static char *copy_lexeme(void)
{
    size_t length = (size_t)yyleng + 1;
    char *copy = (char *)malloc(length);
    if (copy == NULL) {
        fprintf(stderr, "Out of memory while scanning input.\n");
        exit(EXIT_FAILURE);
    }
    memcpy(copy, yytext, (size_t)yyleng);
    copy[yyleng] = '\0';
    return copy;
}

#define RETURN_TEXT_TOKEN(token) do { yylval.text = copy_lexeme(); return (token); } while (0)
%}

DIGIT              [0-9]
LETTER             [A-Za-z]
IDENTIFIER         ({LETTER}|_)({LETTER}|{DIGIT}|_)*
NUM_LITERAL        {DIGIT}+
DECIMAL_LITERAL    {DIGIT}+\.{DIGIT}+
TEXT_CONTENT      ([^\\"\n]|\\.)
TEXT_LITERAL      \"{TEXT_CONTENT}*\"
UNTERMINATED_TEXT \"{TEXT_CONTENT}*
WHITESPACE        [ \t\r\n]+
LINE_COMMENT      "//"[^\n]*

%%

"make"       { return KW_MAKE; }
"num"        { return TYPE_NUM; }
"decimal"    { return TYPE_DECIMAL; }
"text"       { return TYPE_TEXT; }
"input"      { return KW_INPUT; }
"output"     { return KW_OUTPUT; }
"mission"    { return KW_MISSION; }
"whenever"   { return KW_WHENEVER; }
"otherwise"  { return KW_OTHERWISE; }
"repeat"     { return KW_REPEAT; }
"send"       { return KW_SEND; }
"true"       { return TRUE; }
"false"      { return FALSE; }

{DECIMAL_LITERAL}  { RETURN_TEXT_TOKEN(DECIMAL_LITERAL); }
{NUM_LITERAL}      { RETURN_TEXT_TOKEN(NUM_LITERAL); }
{TEXT_LITERAL}     { RETURN_TEXT_TOKEN(TEXT_LITERAL); }
{UNTERMINATED_TEXT} {
    fprintf(stderr, "LEXICAL ERROR at line %d: unterminated text literal\n", yylineno);
    return INVALID;
}
{IDENTIFIER}       { RETURN_TEXT_TOKEN(IDENTIFIER); }

{WHITESPACE}       { /* Ignore whitespace. */ }
{LINE_COMMENT}     { /* Ignore line comments. */ }

"/*"                    { BEGIN(BLOCK_COMMENT_STATE); }
<BLOCK_COMMENT_STATE>"*/" { BEGIN(INITIAL); }
<BLOCK_COMMENT_STATE>\n   { /* yylineno is updated by Flex. */ }
<BLOCK_COMMENT_STATE>.    { /* Ignore block-comment content. */ }
<BLOCK_COMMENT_STATE><<EOF>> {
    fprintf(stderr, "LEXICAL ERROR at line %d: unterminated block comment\n", yylineno);
    BEGIN(INITIAL);
    return INVALID;
}

"=="  { return EQUAL; }
"!="  { return NOT_EQUAL; }
"<="  { return LESS_EQUAL; }
">="  { return GREATER_EQUAL; }
"&&"  { return AND; }
"||"  { return OR; }

"+"   { return PLUS; }
"-"   { return MINUS; }
"*"   { return STAR; }
"/"   { return SLASH; }
"%"   { return PERCENT; }
"="   { return ASSIGN; }
"<"   { return LESS; }
">"   { return GREATER; }
"!"   { return NOT; }

"("   { return LEFT_PAREN; }
")"   { return RIGHT_PAREN; }
"{"   { return LEFT_BRACE; }
"}"   { return RIGHT_BRACE; }
","   { return COMMA; }
";"   { return SEMICOLON; }

. {
    fprintf(stderr, "LEXICAL ERROR at line %d: unexpected character '%s'\n", yylineno, yytext);
    return INVALID;
}

%%
