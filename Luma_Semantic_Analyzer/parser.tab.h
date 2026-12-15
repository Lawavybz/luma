/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    KW_MAKE = 258,                 /* KW_MAKE  */
    TYPE_NUM = 259,                /* TYPE_NUM  */
    TYPE_DECIMAL = 260,            /* TYPE_DECIMAL  */
    TYPE_TEXT = 261,               /* TYPE_TEXT  */
    KW_INPUT = 262,                /* KW_INPUT  */
    KW_OUTPUT = 263,               /* KW_OUTPUT  */
    KW_MISSION = 264,              /* KW_MISSION  */
    KW_WHENEVER = 265,             /* KW_WHENEVER  */
    KW_OTHERWISE = 266,            /* KW_OTHERWISE  */
    KW_REPEAT = 267,               /* KW_REPEAT  */
    KW_SEND = 268,                 /* KW_SEND  */
    TRUE = 269,                    /* TRUE  */
    FALSE = 270,                   /* FALSE  */
    INVALID = 271,                 /* INVALID  */
    EQUAL = 272,                   /* EQUAL  */
    NOT_EQUAL = 273,               /* NOT_EQUAL  */
    LESS_EQUAL = 274,              /* LESS_EQUAL  */
    GREATER_EQUAL = 275,           /* GREATER_EQUAL  */
    AND = 276,                     /* AND  */
    OR = 277,                      /* OR  */
    PLUS = 278,                    /* PLUS  */
    MINUS = 279,                   /* MINUS  */
    STAR = 280,                    /* STAR  */
    SLASH = 281,                   /* SLASH  */
    PERCENT = 282,                 /* PERCENT  */
    ASSIGN = 283,                  /* ASSIGN  */
    LESS = 284,                    /* LESS  */
    GREATER = 285,                 /* GREATER  */
    NOT = 286,                     /* NOT  */
    LEFT_PAREN = 287,              /* LEFT_PAREN  */
    RIGHT_PAREN = 288,             /* RIGHT_PAREN  */
    LEFT_BRACE = 289,              /* LEFT_BRACE  */
    RIGHT_BRACE = 290,             /* RIGHT_BRACE  */
    COMMA = 291,                   /* COMMA  */
    SEMICOLON = 292,               /* SEMICOLON  */
    IDENTIFIER = 293,              /* IDENTIFIER  */
    NUM_LITERAL = 294,             /* NUM_LITERAL  */
    DECIMAL_LITERAL = 295,         /* DECIMAL_LITERAL  */
    TEXT_LITERAL = 296,            /* TEXT_LITERAL  */
    LOWER_THAN_OTHERWISE = 297     /* LOWER_THAN_OTHERWISE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 79 "parser.y"

    char *text;
    struct ASTNode *node;

#line 111 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
