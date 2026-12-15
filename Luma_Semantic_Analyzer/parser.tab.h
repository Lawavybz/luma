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
    KW_MAKE = 258,                 /* "make"  */
    TYPE_NUM = 259,                /* "num"  */
    TYPE_DECIMAL = 260,            /* "decimal"  */
    TYPE_TEXT = 261,               /* "text"  */
    KW_INPUT = 262,                /* "input"  */
    KW_OUTPUT = 263,               /* "output"  */
    KW_MISSION = 264,              /* "mission"  */
    KW_WHENEVER = 265,             /* "whenever"  */
    KW_OTHERWISE = 266,            /* "otherwise"  */
    KW_REPEAT = 267,               /* "repeat"  */
    KW_SEND = 268,                 /* "send"  */
    TRUE = 269,                    /* "true"  */
    FALSE = 270,                   /* "false"  */
    INVALID = 271,                 /* "invalid token"  */
    EQUAL = 272,                   /* "=="  */
    NOT_EQUAL = 273,               /* "!="  */
    LESS_EQUAL = 274,              /* "<="  */
    GREATER_EQUAL = 275,           /* ">="  */
    AND = 276,                     /* "&&"  */
    OR = 277,                      /* "||"  */
    PLUS = 278,                    /* "+"  */
    MINUS = 279,                   /* "-"  */
    STAR = 280,                    /* "*"  */
    SLASH = 281,                   /* "/"  */
    PERCENT = 282,                 /* "%"  */
    ASSIGN = 283,                  /* "="  */
    LESS = 284,                    /* "<"  */
    GREATER = 285,                 /* ">"  */
    NOT = 286,                     /* "!"  */
    LEFT_PAREN = 287,              /* "("  */
    RIGHT_PAREN = 288,             /* ")"  */
    LEFT_BRACE = 289,              /* "{"  */
    RIGHT_BRACE = 290,             /* "}"  */
    COMMA = 291,                   /* ","  */
    SEMICOLON = 292,               /* ";"  */
    IDENTIFIER = 293,              /* "identifier"  */
    NUM_LITERAL = 294,             /* "whole-number literal"  */
    DECIMAL_LITERAL = 295,         /* "decimal literal"  */
    TEXT_LITERAL = 296,            /* "text literal"  */
    LOWER_THAN_OTHERWISE = 297     /* LOWER_THAN_OTHERWISE  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 90 "parser.y"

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
