%option noyywrap yylineno nodefault
%x BLOCK_COMMENT_STATE

%{
#include <stdio.h>

static int lexical_errors = 0;

static void emit_token(const char *name)
{
    const unsigned char *p;

    printf("%d\t%s\t", yylineno, name);
    for (p = (const unsigned char *)yytext; *p != '\0'; ++p) {
        switch (*p) {
            case '\\': fputs("\\\\", stdout); break;
            case '\t': fputs("\\t", stdout); break;
            case '\r': fputs("\\r", stdout); break;
            case '\n': fputs("\\n", stdout); break;
            default: putchar(*p); break;
        }
    }
    putchar('\n');
}
%}

DIGIT              [0-9]
LETTER             [A-Za-z]
IDENTIFIER         ({LETTER}|_)({LETTER}|{DIGIT}|_)*
INVALID_IDENTIFIER {DIGIT}+{IDENTIFIER}
NUM_LITERAL        {DIGIT}+
DECIMAL_LITERAL    {DIGIT}+\.{DIGIT}+
TEXT_CONTENT      ([^\\"\n]|\\.)
TEXT_LITERAL      \"{TEXT_CONTENT}*\"
UNTERMINATED_TEXT \"{TEXT_CONTENT}*
WHITESPACE        [ \t\r\n]+
LINE_COMMENT      "//"[^\n]*

%%

"make"       { emit_token("KW_MAKE"); }
"num"        { emit_token("TYPE_NUM"); }
"decimal"    { emit_token("TYPE_DECIMAL"); }
"text"       { emit_token("TYPE_TEXT"); }
"input"      { emit_token("KW_INPUT"); }
"output"     { emit_token("KW_OUTPUT"); }
"mission"    { emit_token("KW_MISSION"); }
"whenever"   { emit_token("KW_WHENEVER"); }
"otherwise"  { emit_token("KW_OTHERWISE"); }
"repeat"     { emit_token("KW_REPEAT"); }
"send"       { emit_token("KW_SEND"); }
"true"       { emit_token("TRUE"); }
"false"      { emit_token("FALSE"); }

{INVALID_IDENTIFIER} {
    fprintf(stderr, "LEXICAL ERROR at line %d: identifier cannot start with a digit: '%s'\n", yylineno, yytext);
    ++lexical_errors;
}
{DECIMAL_LITERAL}  { emit_token("DECIMAL_LITERAL"); }
{NUM_LITERAL}      { emit_token("NUM_LITERAL"); }
{TEXT_LITERAL}     { emit_token("TEXT_LITERAL"); }
{UNTERMINATED_TEXT} {
    fprintf(stderr, "LEXICAL ERROR at line %d: unterminated text literal\n", yylineno);
    ++lexical_errors;
}
{IDENTIFIER}       { emit_token("IDENTIFIER"); }

{WHITESPACE}       { /* Ignore whitespace. */ }
{LINE_COMMENT}     { /* Ignore line comments. */ }

"/*"                    { BEGIN(BLOCK_COMMENT_STATE); }
<BLOCK_COMMENT_STATE>"*/" { BEGIN(INITIAL); }
<BLOCK_COMMENT_STATE>\n   { /* yylineno is updated by Flex. */ }
<BLOCK_COMMENT_STATE>.    { /* Ignore block-comment content. */ }
<BLOCK_COMMENT_STATE><<EOF>> {
    fprintf(stderr, "LEXICAL ERROR at line %d: unterminated block comment\n", yylineno);
    ++lexical_errors;
    BEGIN(INITIAL);
    return 0;
}

"=="  { emit_token("EQUAL"); }
"!="  { emit_token("NOT_EQUAL"); }
"<="  { emit_token("LESS_EQUAL"); }
">="  { emit_token("GREATER_EQUAL"); }
"&&"  { emit_token("AND"); }
"||"  { emit_token("OR"); }

"+"   { emit_token("PLUS"); }
"-"   { emit_token("MINUS"); }
"*"   { emit_token("STAR"); }
"/"   { emit_token("SLASH"); }
"%"   { emit_token("PERCENT"); }
"="   { emit_token("ASSIGN"); }
"<"   { emit_token("LESS"); }
">"   { emit_token("GREATER"); }
"!"   { emit_token("NOT"); }

"("   { emit_token("LEFT_PAREN"); }
")"   { emit_token("RIGHT_PAREN"); }
"{"   { emit_token("LEFT_BRACE"); }
"}"   { emit_token("RIGHT_BRACE"); }
","   { emit_token("COMMA"); }
";"   { emit_token("SEMICOLON"); }

. {
    fprintf(stderr, "LEXICAL ERROR at line %d: unexpected character '%s'\n", yylineno, yytext);
    ++lexical_errors;
}

%%

int main(void)
{
    puts("LINE\tTOKEN\tLEXEME");
    yylex();
    return lexical_errors == 0 ? 0 : 1;
}


