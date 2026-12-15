/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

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

#line 158 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_KW_MAKE = 3,                    /* "make"  */
  YYSYMBOL_TYPE_NUM = 4,                   /* "num"  */
  YYSYMBOL_TYPE_DECIMAL = 5,               /* "decimal"  */
  YYSYMBOL_TYPE_TEXT = 6,                  /* "text"  */
  YYSYMBOL_KW_INPUT = 7,                   /* "input"  */
  YYSYMBOL_KW_OUTPUT = 8,                  /* "output"  */
  YYSYMBOL_KW_MISSION = 9,                 /* "mission"  */
  YYSYMBOL_KW_WHENEVER = 10,               /* "whenever"  */
  YYSYMBOL_KW_OTHERWISE = 11,              /* "otherwise"  */
  YYSYMBOL_KW_REPEAT = 12,                 /* "repeat"  */
  YYSYMBOL_KW_SEND = 13,                   /* "send"  */
  YYSYMBOL_TRUE = 14,                      /* "true"  */
  YYSYMBOL_FALSE = 15,                     /* "false"  */
  YYSYMBOL_INVALID = 16,                   /* "invalid token"  */
  YYSYMBOL_EQUAL = 17,                     /* "=="  */
  YYSYMBOL_NOT_EQUAL = 18,                 /* "!="  */
  YYSYMBOL_LESS_EQUAL = 19,                /* "<="  */
  YYSYMBOL_GREATER_EQUAL = 20,             /* ">="  */
  YYSYMBOL_AND = 21,                       /* "&&"  */
  YYSYMBOL_OR = 22,                        /* "||"  */
  YYSYMBOL_PLUS = 23,                      /* "+"  */
  YYSYMBOL_MINUS = 24,                     /* "-"  */
  YYSYMBOL_STAR = 25,                      /* "*"  */
  YYSYMBOL_SLASH = 26,                     /* "/"  */
  YYSYMBOL_PERCENT = 27,                   /* "%"  */
  YYSYMBOL_ASSIGN = 28,                    /* "="  */
  YYSYMBOL_LESS = 29,                      /* "<"  */
  YYSYMBOL_GREATER = 30,                   /* ">"  */
  YYSYMBOL_NOT = 31,                       /* "!"  */
  YYSYMBOL_LEFT_PAREN = 32,                /* "("  */
  YYSYMBOL_RIGHT_PAREN = 33,               /* ")"  */
  YYSYMBOL_LEFT_BRACE = 34,                /* "{"  */
  YYSYMBOL_RIGHT_BRACE = 35,               /* "}"  */
  YYSYMBOL_COMMA = 36,                     /* ","  */
  YYSYMBOL_SEMICOLON = 37,                 /* ";"  */
  YYSYMBOL_IDENTIFIER = 38,                /* "identifier"  */
  YYSYMBOL_NUM_LITERAL = 39,               /* "whole-number literal"  */
  YYSYMBOL_DECIMAL_LITERAL = 40,           /* "decimal literal"  */
  YYSYMBOL_TEXT_LITERAL = 41,              /* "text literal"  */
  YYSYMBOL_LOWER_THAN_OTHERWISE = 42,      /* LOWER_THAN_OTHERWISE  */
  YYSYMBOL_YYACCEPT = 43,                  /* $accept  */
  YYSYMBOL_program = 44,                   /* program  */
  YYSYMBOL_declaration_list = 45,          /* declaration_list  */
  YYSYMBOL_declaration = 46,               /* declaration  */
  YYSYMBOL_mission_decl = 47,              /* mission_decl  */
  YYSYMBOL_params_opt = 48,                /* params_opt  */
  YYSYMBOL_param_list = 49,                /* param_list  */
  YYSYMBOL_param = 50,                     /* param  */
  YYSYMBOL_type_spec = 51,                 /* type_spec  */
  YYSYMBOL_block = 52,                     /* block  */
  YYSYMBOL_statement_list = 53,            /* statement_list  */
  YYSYMBOL_statement = 54,                 /* statement  */
  YYSYMBOL_var_decl = 55,                  /* var_decl  */
  YYSYMBOL_assign_stmt = 56,               /* assign_stmt  */
  YYSYMBOL_if_stmt = 57,                   /* if_stmt  */
  YYSYMBOL_repeat_stmt = 58,               /* repeat_stmt  */
  YYSYMBOL_input_stmt = 59,                /* input_stmt  */
  YYSYMBOL_output_stmt = 60,               /* output_stmt  */
  YYSYMBOL_expression_opt = 61,            /* expression_opt  */
  YYSYMBOL_send_stmt = 62,                 /* send_stmt  */
  YYSYMBOL_expr_stmt = 63,                 /* expr_stmt  */
  YYSYMBOL_expression = 64,                /* expression  */
  YYSYMBOL_logic_or = 65,                  /* logic_or  */
  YYSYMBOL_logic_and = 66,                 /* logic_and  */
  YYSYMBOL_equality = 67,                  /* equality  */
  YYSYMBOL_comparison = 68,                /* comparison  */
  YYSYMBOL_term = 69,                      /* term  */
  YYSYMBOL_factor = 70,                    /* factor  */
  YYSYMBOL_unary = 71,                     /* unary  */
  YYSYMBOL_call = 72,                      /* call  */
  YYSYMBOL_arguments_opt = 73,             /* arguments_opt  */
  YYSYMBOL_arguments = 74,                 /* arguments  */
  YYSYMBOL_primary = 75                    /* primary  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
# define YYCOPY_NEEDED 1
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   164

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  43
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  33
/* YYNRULES -- Number of rules.  */
#define YYNRULES  84
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  139

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   297


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   132,   132,   142,   143,   151,   152,   157,   168,   169,
     173,   178,   186,   195,   196,   197,   201,   210,   211,   219,
     220,   221,   222,   223,   224,   225,   226,   227,   232,   239,
     245,   254,   266,   272,   284,   290,   301,   311,   316,   326,
     331,   341,   342,   346,   351,   358,   362,   371,   376,   387,
     391,   392,   401,   402,   411,   412,   418,   427,   428,   434,
     440,   446,   455,   456,   462,   471,   472,   478,   484,   493,
     494,   499,   507,   508,   517,   518,   522,   527,   535,   537,
     539,   541,   543,   545,   547
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "\"make\"", "\"num\"",
  "\"decimal\"", "\"text\"", "\"input\"", "\"output\"", "\"mission\"",
  "\"whenever\"", "\"otherwise\"", "\"repeat\"", "\"send\"", "\"true\"",
  "\"false\"", "\"invalid token\"", "\"==\"", "\"!=\"", "\"<=\"", "\">=\"",
  "\"&&\"", "\"||\"", "\"+\"", "\"-\"", "\"*\"", "\"/\"", "\"%\"", "\"=\"",
  "\"<\"", "\">\"", "\"!\"", "\"(\"", "\")\"", "\"{\"", "\"}\"", "\",\"",
  "\";\"", "\"identifier\"", "\"whole-number literal\"",
  "\"decimal literal\"", "\"text literal\"", "LOWER_THAN_OTHERWISE",
  "$accept", "program", "declaration_list", "declaration", "mission_decl",
  "params_opt", "param_list", "param", "type_spec", "block",
  "statement_list", "statement", "var_decl", "assign_stmt", "if_stmt",
  "repeat_stmt", "input_stmt", "output_stmt", "expression_opt",
  "send_stmt", "expr_stmt", "expression", "logic_or", "logic_and",
  "equality", "comparison", "term", "factor", "unary", "call",
  "arguments_opt", "arguments", "primary", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-59)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -59,    56,    71,   -59,    18,   -22,   -18,    18,    33,    35,
       5,   -59,   -59,    -6,    -6,    -6,   -59,    47,   -59,   -59,
     -59,   -59,   -59,   -59,   -59,   -59,   -59,   -59,   -59,   -59,
     -59,   -59,   -59,    10,    54,    61,    13,    39,     4,    62,
     -59,    60,   -59,   -59,   -59,   -59,    55,    58,    -6,    63,
      -6,    -6,   -59,   -59,   -59,    12,   -59,   -59,    65,   110,
      -6,   -59,   -59,    -6,    -6,    -6,    -6,    -6,    -6,    -6,
      -6,    -6,    -6,    -6,    -6,    -6,    -6,    11,    66,    67,
     -59,    72,    73,    75,   -59,   -59,   -59,   -59,   -59,    14,
      61,    13,    39,    39,     4,     4,     4,     4,    62,    62,
     -59,   -59,   -59,   -59,    81,    79,   -59,    -6,   -59,    15,
      16,    18,   123,   123,   -59,   -59,   -59,    -6,    20,   -59,
     -59,   -59,   -59,    83,    85,   -59,    89,   108,   -59,   -59,
     -59,   -59,    94,    18,   -59,   123,   -59,   -59,   -59
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     2,     1,     0,     0,     0,     0,     0,     0,
       0,    82,    83,     0,     0,     0,    17,    78,    79,    80,
      81,     4,     5,    27,     6,    19,    20,    21,    22,    23,
      24,    25,    26,     0,    49,    50,    52,    54,    57,    62,
      65,    69,    72,    13,    14,    15,     0,     0,    41,     0,
       0,     0,    46,    45,    78,     0,    71,    70,     0,     0,
       0,    48,    47,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    74,     0,     0,     0,
      42,     0,     0,     0,    44,    43,    84,    16,    18,     0,
      51,    53,    55,    56,    59,    61,    58,    60,    63,    64,
      66,    67,    68,    76,     0,    75,    31,     0,    29,     0,
       0,     8,     0,     0,    33,    32,    73,     0,     0,    38,
      37,    40,    39,     0,     9,    10,     0,    34,    36,    77,
      30,    28,     0,     0,    12,     0,     7,    11,    35
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -59,   -59,   -59,   -59,   -59,   -59,   -59,   -39,     0,    -3,
     -59,   -58,   -59,   -59,   -59,   -59,   -59,   -59,   -59,   -59,
     -59,   -10,   -59,    69,    76,    -5,     3,    19,   -11,   -59,
     -59,   -59,   -59
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,    21,    22,   123,   124,   125,   126,    23,
      59,    24,    25,    26,    27,    28,    29,    30,    79,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
     104,   105,    42
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      55,    88,    56,    57,    46,    58,    52,    49,    11,    12,
      47,    61,   106,    84,    48,   114,   119,   121,    13,    11,
      12,   130,    43,    44,    45,    14,    15,    71,    72,    13,
      65,    66,    54,    18,    19,    20,    14,    15,    80,   107,
      82,    83,    53,    54,    18,    19,    20,    62,   108,    85,
      89,   115,   120,   122,   127,   128,     3,   131,    67,    68,
      92,    93,   100,   101,   102,    50,   103,    51,    69,    70,
      94,    95,    96,    97,     4,    60,    63,   138,     5,     6,
       7,     8,    64,     9,    10,    11,    12,    73,    74,    75,
      98,    99,    76,    77,   137,    13,    78,   118,    86,   109,
     110,    81,    14,    15,   111,    16,   112,   129,   113,    17,
      18,    19,    20,     4,   116,   117,   132,     5,     6,   135,
       8,   133,     9,    10,    11,    12,     4,   134,    16,   136,
       5,     6,    90,     8,    13,     9,    10,    11,    12,     0,
      91,    14,    15,     0,    16,    87,     0,    13,    17,    18,
      19,    20,     0,     0,    14,    15,     0,    16,     0,     0,
       0,    17,    18,    19,    20
};

static const yytype_int16 yycheck[] =
{
      10,    59,    13,    14,     4,    15,     1,     7,    14,    15,
      32,     1,     1,     1,    32,     1,     1,     1,    24,    14,
      15,     1,     4,     5,     6,    31,    32,    23,    24,    24,
      17,    18,    38,    39,    40,    41,    31,    32,    48,    28,
      50,    51,    37,    38,    39,    40,    41,    37,    37,    37,
      60,    37,    37,    37,   112,   113,     0,    37,    19,    20,
      65,    66,    73,    74,    75,    32,    76,    32,    29,    30,
      67,    68,    69,    70,     3,    28,    22,   135,     7,     8,
       9,    10,    21,    12,    13,    14,    15,    25,    26,    27,
      71,    72,    32,    38,   133,    24,    38,   107,    33,    33,
      33,    38,    31,    32,    32,    34,    33,   117,    33,    38,
      39,    40,    41,     3,    33,    36,    33,     7,     8,    11,
      10,    36,    12,    13,    14,    15,     3,    38,    34,   132,
       7,     8,    63,    10,    24,    12,    13,    14,    15,    -1,
      64,    31,    32,    -1,    34,    35,    -1,    24,    38,    39,
      40,    41,    -1,    -1,    31,    32,    -1,    34,    -1,    -1,
      -1,    38,    39,    40,    41
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    44,    45,     0,     3,     7,     8,     9,    10,    12,
      13,    14,    15,    24,    31,    32,    34,    38,    39,    40,
      41,    46,    47,    52,    54,    55,    56,    57,    58,    59,
      60,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    72,    75,     4,     5,     6,    51,    32,    32,    51,
      32,    32,     1,    37,    38,    64,    71,    71,    64,    53,
      28,     1,    37,    22,    21,    17,    18,    19,    20,    29,
      30,    23,    24,    25,    26,    27,    32,    38,    38,    61,
      64,    38,    64,    64,     1,    37,    33,    35,    54,    64,
      66,    67,    68,    68,    69,    69,    69,    69,    70,    70,
      71,    71,    71,    64,    73,    74,     1,    28,    37,    33,
      33,    32,    33,    33,     1,    37,    33,    36,    64,     1,
      37,     1,    37,    48,    49,    50,    51,    54,    54,    64,
       1,    37,    33,    36,    38,    11,    52,    50,    54
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    43,    44,    45,    45,    46,    46,    47,    48,    48,
      49,    49,    50,    51,    51,    51,    52,    53,    53,    54,
      54,    54,    54,    54,    54,    54,    54,    54,    55,    55,
      55,    55,    56,    56,    57,    57,    58,    59,    59,    60,
      60,    61,    61,    62,    62,    62,    62,    63,    63,    64,
      65,    65,    66,    66,    67,    67,    67,    68,    68,    68,
      68,    68,    69,    69,    69,    70,    70,    70,    70,    71,
      71,    71,    72,    72,    73,    73,    74,    74,    75,    75,
      75,    75,    75,    75,    75
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     7,     0,     1,
       1,     3,     2,     1,     1,     1,     3,     0,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     6,     4,
       6,     4,     4,     4,     5,     7,     5,     5,     5,     5,
       5,     0,     1,     3,     3,     2,     2,     2,     2,     1,
       1,     3,     1,     3,     1,     3,     3,     1,     3,     3,
       3,     3,     1,     3,     3,     1,     3,     3,     3,     1,
       2,     2,     1,     4,     0,     1,     1,     3,     1,     1,
       1,     1,     1,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        YY_LAC_DISCARD ("YYBACKUP");                              \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Given a state stack such that *YYBOTTOM is its bottom, such that
   *YYTOP is either its top or is YYTOP_EMPTY to indicate an empty
   stack, and such that *YYCAPACITY is the maximum number of elements it
   can hold without a reallocation, make sure there is enough room to
   store YYADD more elements.  If not, allocate a new stack using
   YYSTACK_ALLOC, copy the existing elements, and adjust *YYBOTTOM,
   *YYTOP, and *YYCAPACITY to reflect the new capacity and memory
   location.  If *YYBOTTOM != YYBOTTOM_NO_FREE, then free the old stack
   using YYSTACK_FREE.  Return 0 if successful or if no reallocation is
   required.  Return YYENOMEM if memory is exhausted.  */
static int
yy_lac_stack_realloc (YYPTRDIFF_T *yycapacity, YYPTRDIFF_T yyadd,
#if YYDEBUG
                      char const *yydebug_prefix,
                      char const *yydebug_suffix,
#endif
                      yy_state_t **yybottom,
                      yy_state_t *yybottom_no_free,
                      yy_state_t **yytop, yy_state_t *yytop_empty)
{
  YYPTRDIFF_T yysize_old =
    *yytop == yytop_empty ? 0 : *yytop - *yybottom + 1;
  YYPTRDIFF_T yysize_new = yysize_old + yyadd;
  if (*yycapacity < yysize_new)
    {
      YYPTRDIFF_T yyalloc = 2 * yysize_new;
      yy_state_t *yybottom_new;
      /* Use YYMAXDEPTH for maximum stack size given that the stack
         should never need to grow larger than the main state stack
         needs to grow without LAC.  */
      if (YYMAXDEPTH < yysize_new)
        {
          YYDPRINTF ((stderr, "%smax size exceeded%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (YYMAXDEPTH < yyalloc)
        yyalloc = YYMAXDEPTH;
      yybottom_new =
        YY_CAST (yy_state_t *,
                 YYSTACK_ALLOC (YY_CAST (YYSIZE_T,
                                         yyalloc * YYSIZEOF (*yybottom_new))));
      if (!yybottom_new)
        {
          YYDPRINTF ((stderr, "%srealloc failed%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (*yytop != yytop_empty)
        {
          YYCOPY (yybottom_new, *yybottom, yysize_old);
          *yytop = yybottom_new + (yysize_old - 1);
        }
      if (*yybottom != yybottom_no_free)
        YYSTACK_FREE (*yybottom);
      *yybottom = yybottom_new;
      *yycapacity = yyalloc;
    }
  return 0;
}

/* Establish the initial context for the current lookahead if no initial
   context is currently established.

   We define a context as a snapshot of the parser stacks.  We define
   the initial context for a lookahead as the context in which the
   parser initially examines that lookahead in order to select a
   syntactic action.  Thus, if the lookahead eventually proves
   syntactically unacceptable (possibly in a later context reached via a
   series of reductions), the initial context can be used to determine
   the exact set of tokens that would be syntactically acceptable in the
   lookahead's place.  Moreover, it is the context after which any
   further semantic actions would be erroneous because they would be
   determined by a syntactically unacceptable token.

   YY_LAC_ESTABLISH should be invoked when a reduction is about to be
   performed in an inconsistent state (which, for the purposes of LAC,
   includes consistent states that don't know they're consistent because
   their default reductions have been disabled).  Iff there is a
   lookahead token, it should also be invoked before reporting a syntax
   error.  This latter case is for the sake of the debugging output.

   For parse.lac=full, the implementation of YY_LAC_ESTABLISH is as
   follows.  If no initial context is currently established for the
   current lookahead, then check if that lookahead can eventually be
   shifted if syntactic actions continue from the current context.
   Report a syntax error if it cannot.  */
#define YY_LAC_ESTABLISH                                                \
do {                                                                    \
  if (!yy_lac_established)                                              \
    {                                                                   \
      YYDPRINTF ((stderr,                                               \
                  "LAC: initial context established for %s\n",          \
                  yysymbol_name (yytoken)));                            \
      yy_lac_established = 1;                                           \
      switch (yy_lac (yyesa, &yyes, &yyes_capacity, yyssp, yytoken))    \
        {                                                               \
        case YYENOMEM:                                                  \
          YYNOMEM;                                                      \
        case 1:                                                         \
          goto yyerrlab;                                                \
        }                                                               \
    }                                                                   \
} while (0)

/* Discard any previous initial lookahead context because of Event,
   which may be a lookahead change or an invalidation of the currently
   established initial context for the current lookahead.

   The most common example of a lookahead change is a shift.  An example
   of both cases is syntax error recovery.  That is, a syntax error
   occurs when the lookahead is syntactically erroneous for the
   currently established initial context, so error recovery manipulates
   the parser stacks to try to find a new initial context in which the
   current lookahead is syntactically acceptable.  If it fails to find
   such a context, it discards the lookahead.  */
#if YYDEBUG
# define YY_LAC_DISCARD(Event)                                           \
do {                                                                     \
  if (yy_lac_established)                                                \
    {                                                                    \
      YYDPRINTF ((stderr, "LAC: initial context discarded due to "       \
                  Event "\n"));                                          \
      yy_lac_established = 0;                                            \
    }                                                                    \
} while (0)
#else
# define YY_LAC_DISCARD(Event) yy_lac_established = 0
#endif

/* Given the stack whose top is *YYSSP, return 0 iff YYTOKEN can
   eventually (after perhaps some reductions) be shifted, return 1 if
   not, or return YYENOMEM if memory is exhausted.  As preconditions and
   postconditions: *YYES_CAPACITY is the allocated size of the array to
   which *YYES points, and either *YYES = YYESA or *YYES points to an
   array allocated with YYSTACK_ALLOC.  yy_lac may overwrite the
   contents of either array, alter *YYES and *YYES_CAPACITY, and free
   any old *YYES other than YYESA.  */
static int
yy_lac (yy_state_t *yyesa, yy_state_t **yyes,
        YYPTRDIFF_T *yyes_capacity, yy_state_t *yyssp, yysymbol_kind_t yytoken)
{
  yy_state_t *yyes_prev = yyssp;
  yy_state_t *yyesp = yyes_prev;
  /* Reduce until we encounter a shift and thereby accept the token.  */
  YYDPRINTF ((stderr, "LAC: checking lookahead %s:", yysymbol_name (yytoken)));
  if (yytoken == YYSYMBOL_YYUNDEF)
    {
      YYDPRINTF ((stderr, " Always Err\n"));
      return 1;
    }
  while (1)
    {
      int yyrule = yypact[+*yyesp];
      if (yypact_value_is_default (yyrule)
          || (yyrule += yytoken) < 0 || YYLAST < yyrule
          || yycheck[yyrule] != yytoken)
        {
          /* Use the default action.  */
          yyrule = yydefact[+*yyesp];
          if (yyrule == 0)
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
        }
      else
        {
          /* Use the action from yytable.  */
          yyrule = yytable[yyrule];
          if (yytable_value_is_error (yyrule))
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
          if (0 < yyrule)
            {
              YYDPRINTF ((stderr, " S%d\n", yyrule));
              return 0;
            }
          yyrule = -yyrule;
        }
      /* By now we know we have to simulate a reduce.  */
      YYDPRINTF ((stderr, " R%d", yyrule - 1));
      {
        /* Pop the corresponding number of values from the stack.  */
        YYPTRDIFF_T yylen = yyr2[yyrule];
        /* First pop from the LAC stack as many tokens as possible.  */
        if (yyesp != yyes_prev)
          {
            YYPTRDIFF_T yysize = yyesp - *yyes + 1;
            if (yylen < yysize)
              {
                yyesp -= yylen;
                yylen = 0;
              }
            else
              {
                yyesp = yyes_prev;
                yylen -= yysize;
              }
          }
        /* Only afterwards look at the main stack.  */
        if (yylen)
          yyesp = yyes_prev -= yylen;
      }
      /* Push the resulting state of the reduction.  */
      {
        yy_state_fast_t yystate;
        {
          const int yylhs = yyr1[yyrule] - YYNTOKENS;
          const int yyi = yypgoto[yylhs] + *yyesp;
          yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyesp
                     ? yytable[yyi]
                     : yydefgoto[yylhs]);
        }
        if (yyesp == yyes_prev)
          {
            yyesp = *yyes;
            YY_IGNORE_USELESS_CAST_BEGIN
            *yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        else
          {
            if (yy_lac_stack_realloc (yyes_capacity, 1,
#if YYDEBUG
                                      " (", ")",
#endif
                                      yyes, yyesa, &yyesp, yyes_prev))
              {
                YYDPRINTF ((stderr, "\n"));
                return YYENOMEM;
              }
            YY_IGNORE_USELESS_CAST_BEGIN
            *++yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        YYDPRINTF ((stderr, " G%d", yystate));
      }
    }
}

/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yy_state_t *yyesa;
  yy_state_t **yyes;
  YYPTRDIFF_T *yyes_capacity;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;

  int yyx;
  for (yyx = 0; yyx < YYNTOKENS; ++yyx)
    {
      yysymbol_kind_t yysym = YY_CAST (yysymbol_kind_t, yyx);
      if (yysym != YYSYMBOL_YYerror && yysym != YYSYMBOL_YYUNDEF)
        switch (yy_lac (yyctx->yyesa, yyctx->yyes, yyctx->yyes_capacity, yyctx->yyssp, yysym))
          {
          case YYENOMEM:
            return YYENOMEM;
          case 1:
            continue;
          default:
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = yysym;
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
       In the first two cases, it might appear that the current syntax
       error should have been detected in the previous state when yy_lac
       was invoked.  However, at that time, there might have been a
       different syntax error that discarded a different initial context
       during error recovery, leaving behind the current lookahead.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      YYDPRINTF ((stderr, "Constructing syntax error message\n"));
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else if (yyn == 0)
        YYDPRINTF ((stderr, "No expected tokens.\n"));
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.  In order to see if a particular token T is a
   valid looakhead, invoke yy_lac (YYESA, YYES, YYES_CAPACITY, YYSSP, T).

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store or if
   yy_lac returned YYENOMEM.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    yy_state_t yyesa[20];
    yy_state_t *yyes = yyesa;
    YYPTRDIFF_T yyes_capacity = 20 < YYMAXDEPTH ? 20 : YYMAXDEPTH;

  /* Whether LAC context is established.  A Boolean.  */
  int yy_lac_established = 0;
  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    {
      YY_LAC_ESTABLISH;
      goto yydefault;
    }
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      YY_LAC_ESTABLISH;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  YY_LAC_DISCARD ("shift");
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  {
    int yychar_backup = yychar;
    switch (yyn)
      {
  case 2: /* program: declaration_list  */
#line 133 "parser.y"
      {
          (yyval.node) = ast_new("Program", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
          root_ast = (yyval.node);
      }
#line 1835 "parser.tab.c"
    break;

  case 3: /* declaration_list: %empty  */
#line 142 "parser.y"
      { (yyval.node) = ast_new("Declarations", NULL); }
#line 1841 "parser.tab.c"
    break;

  case 4: /* declaration_list: declaration_list declaration  */
#line 144 "parser.y"
      {
          ast_add((yyvsp[-1].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-1].node);
      }
#line 1850 "parser.tab.c"
    break;

  case 5: /* declaration: mission_decl  */
#line 151 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1856 "parser.tab.c"
    break;

  case 6: /* declaration: statement  */
#line 152 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1862 "parser.tab.c"
    break;

  case 7: /* mission_decl: "mission" type_spec "identifier" "(" params_opt ")" block  */
#line 158 "parser.y"
      {
          (yyval.node) = ast_new("MissionDecl", NULL);
          ast_add((yyval.node), (yyvsp[-5].node)); /* Return type */
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-4].text)));
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1874 "parser.tab.c"
    break;

  case 8: /* params_opt: %empty  */
#line 168 "parser.y"
                  { (yyval.node) = ast_new("Parameters", NULL); }
#line 1880 "parser.tab.c"
    break;

  case 9: /* params_opt: param_list  */
#line 169 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1886 "parser.tab.c"
    break;

  case 10: /* param_list: param  */
#line 174 "parser.y"
      {
          (yyval.node) = ast_new("Parameters", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1895 "parser.tab.c"
    break;

  case 11: /* param_list: param_list "," param  */
#line 179 "parser.y"
      {
          ast_add((yyvsp[-2].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-2].node);
      }
#line 1904 "parser.tab.c"
    break;

  case 12: /* param: type_spec "identifier"  */
#line 187 "parser.y"
      {
          (yyval.node) = ast_new("Parameter", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[0].text)));
      }
#line 1914 "parser.tab.c"
    break;

  case 13: /* type_spec: "num"  */
#line 195 "parser.y"
                   { (yyval.node) = ast_new("Type", "num"); }
#line 1920 "parser.tab.c"
    break;

  case 14: /* type_spec: "decimal"  */
#line 196 "parser.y"
                   { (yyval.node) = ast_new("Type", "decimal"); }
#line 1926 "parser.tab.c"
    break;

  case 15: /* type_spec: "text"  */
#line 197 "parser.y"
                   { (yyval.node) = ast_new("Type", "text"); }
#line 1932 "parser.tab.c"
    break;

  case 16: /* block: "{" statement_list "}"  */
#line 202 "parser.y"
      {
          (yyval.node) = ast_new("Block", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1941 "parser.tab.c"
    break;

  case 17: /* statement_list: %empty  */
#line 210 "parser.y"
      { (yyval.node) = ast_new("Statements", NULL); }
#line 1947 "parser.tab.c"
    break;

  case 18: /* statement_list: statement_list statement  */
#line 212 "parser.y"
      {
          ast_add((yyvsp[-1].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-1].node);
      }
#line 1956 "parser.tab.c"
    break;

  case 19: /* statement: var_decl  */
#line 219 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1962 "parser.tab.c"
    break;

  case 20: /* statement: assign_stmt  */
#line 220 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1968 "parser.tab.c"
    break;

  case 21: /* statement: if_stmt  */
#line 221 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1974 "parser.tab.c"
    break;

  case 22: /* statement: repeat_stmt  */
#line 222 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1980 "parser.tab.c"
    break;

  case 23: /* statement: input_stmt  */
#line 223 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1986 "parser.tab.c"
    break;

  case 24: /* statement: output_stmt  */
#line 224 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1992 "parser.tab.c"
    break;

  case 25: /* statement: send_stmt  */
#line 225 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1998 "parser.tab.c"
    break;

  case 26: /* statement: expr_stmt  */
#line 226 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 2004 "parser.tab.c"
    break;

  case 27: /* statement: block  */
#line 227 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 2010 "parser.tab.c"
    break;

  case 28: /* var_decl: "make" type_spec "identifier" "=" expression ";"  */
#line 233 "parser.y"
      {
          (yyval.node) = ast_new("VarDecl", NULL);
          ast_add((yyval.node), (yyvsp[-4].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-3].text)));
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 2021 "parser.tab.c"
    break;

  case 29: /* var_decl: "make" type_spec "identifier" ";"  */
#line 240 "parser.y"
      {
          (yyval.node) = ast_new("VarDecl", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-1].text)));
      }
#line 2031 "parser.tab.c"
    break;

  case 30: /* var_decl: "make" type_spec "identifier" "=" expression error  */
#line 246 "parser.y"
      {
          report_missing_semicolon("variable declaration");
          (yyval.node) = ast_new("VarDecl", NULL);
          ast_add((yyval.node), (yyvsp[-4].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-3].text)));
          ast_add((yyval.node), (yyvsp[-1].node));
          yyerrok;
      }
#line 2044 "parser.tab.c"
    break;

  case 31: /* var_decl: "make" type_spec "identifier" error  */
#line 255 "parser.y"
      {
          report_missing_semicolon("variable declaration");
          (yyval.node) = ast_new("VarDecl", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-1].text)));
          yyerrok;
      }
#line 2056 "parser.tab.c"
    break;

  case 32: /* assign_stmt: "identifier" "=" expression ";"  */
#line 267 "parser.y"
      {
          (yyval.node) = ast_new("Assign", NULL);
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-3].text)));
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 2066 "parser.tab.c"
    break;

  case 33: /* assign_stmt: "identifier" "=" expression error  */
#line 273 "parser.y"
      {
          report_missing_semicolon("assignment");
          (yyval.node) = ast_new("Assign", NULL);
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-3].text)));
          ast_add((yyval.node), (yyvsp[-1].node));
          yyerrok;
      }
#line 2078 "parser.tab.c"
    break;

  case 34: /* if_stmt: "whenever" "(" expression ")" statement  */
#line 285 "parser.y"
      {
          (yyval.node) = ast_new("Whenever", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2088 "parser.tab.c"
    break;

  case 35: /* if_stmt: "whenever" "(" expression ")" statement "otherwise" statement  */
#line 291 "parser.y"
      {
          (yyval.node) = ast_new("WheneverOtherwise", NULL);
          ast_add((yyval.node), (yyvsp[-4].node));
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2099 "parser.tab.c"
    break;

  case 36: /* repeat_stmt: "repeat" "(" expression ")" statement  */
#line 302 "parser.y"
      {
          (yyval.node) = ast_new("Repeat", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2109 "parser.tab.c"
    break;

  case 37: /* input_stmt: "input" "(" "identifier" ")" ";"  */
#line 312 "parser.y"
      {
          (yyval.node) = ast_new("Input", NULL);
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-2].text)));
      }
#line 2118 "parser.tab.c"
    break;

  case 38: /* input_stmt: "input" "(" "identifier" ")" error  */
#line 317 "parser.y"
      {
          report_missing_semicolon("input statement");
          (yyval.node) = ast_new("Input", NULL);
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-2].text)));
          yyerrok;
      }
#line 2129 "parser.tab.c"
    break;

  case 39: /* output_stmt: "output" "(" expression_opt ")" ";"  */
#line 327 "parser.y"
      {
          (yyval.node) = ast_new("Output", NULL);
          if ((yyvsp[-2].node) != NULL) ast_add((yyval.node), (yyvsp[-2].node));
      }
#line 2138 "parser.tab.c"
    break;

  case 40: /* output_stmt: "output" "(" expression_opt ")" error  */
#line 332 "parser.y"
      {
          report_missing_semicolon("output statement");
          (yyval.node) = ast_new("Output", NULL);
          if ((yyvsp[-2].node) != NULL) ast_add((yyval.node), (yyvsp[-2].node));
          yyerrok;
      }
#line 2149 "parser.tab.c"
    break;

  case 41: /* expression_opt: %empty  */
#line 341 "parser.y"
                  { (yyval.node) = NULL; }
#line 2155 "parser.tab.c"
    break;

  case 42: /* expression_opt: expression  */
#line 342 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 2161 "parser.tab.c"
    break;

  case 43: /* send_stmt: "send" expression ";"  */
#line 347 "parser.y"
      {
          (yyval.node) = ast_new("Send", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 2170 "parser.tab.c"
    break;

  case 44: /* send_stmt: "send" expression error  */
#line 352 "parser.y"
      {
          report_missing_semicolon("send statement");
          (yyval.node) = ast_new("Send", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
          yyerrok;
      }
#line 2181 "parser.tab.c"
    break;

  case 45: /* send_stmt: "send" ";"  */
#line 359 "parser.y"
      {
          (yyval.node) = ast_new("Send", NULL);
      }
#line 2189 "parser.tab.c"
    break;

  case 46: /* send_stmt: "send" error  */
#line 363 "parser.y"
      {
          report_missing_semicolon("send statement");
          (yyval.node) = ast_new("Send", NULL);
          yyerrok;
      }
#line 2199 "parser.tab.c"
    break;

  case 47: /* expr_stmt: expression ";"  */
#line 372 "parser.y"
      {
          (yyval.node) = ast_new("ExprStmt", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 2208 "parser.tab.c"
    break;

  case 48: /* expr_stmt: expression error  */
#line 377 "parser.y"
      {
          report_missing_semicolon("expression statement");
          (yyval.node) = ast_new("ExprStmt", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
          yyerrok;
      }
#line 2219 "parser.tab.c"
    break;

  case 49: /* expression: logic_or  */
#line 387 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 2225 "parser.tab.c"
    break;

  case 50: /* logic_or: logic_and  */
#line 391 "parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 2231 "parser.tab.c"
    break;

  case 51: /* logic_or: logic_or "||" logic_and  */
#line 393 "parser.y"
      {
          (yyval.node) = ast_new("Or", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2241 "parser.tab.c"
    break;

  case 52: /* logic_and: equality  */
#line 401 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 2247 "parser.tab.c"
    break;

  case 53: /* logic_and: logic_and "&&" equality  */
#line 403 "parser.y"
      {
          (yyval.node) = ast_new("And", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2257 "parser.tab.c"
    break;

  case 54: /* equality: comparison  */
#line 411 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 2263 "parser.tab.c"
    break;

  case 55: /* equality: equality "==" comparison  */
#line 413 "parser.y"
      {
          (yyval.node) = ast_new("Equal", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2273 "parser.tab.c"
    break;

  case 56: /* equality: equality "!=" comparison  */
#line 419 "parser.y"
      {
          (yyval.node) = ast_new("NotEqual", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2283 "parser.tab.c"
    break;

  case 57: /* comparison: term  */
#line 427 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 2289 "parser.tab.c"
    break;

  case 58: /* comparison: comparison "<" term  */
#line 429 "parser.y"
      {
          (yyval.node) = ast_new("Less", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2299 "parser.tab.c"
    break;

  case 59: /* comparison: comparison "<=" term  */
#line 435 "parser.y"
      {
          (yyval.node) = ast_new("LessEqual", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2309 "parser.tab.c"
    break;

  case 60: /* comparison: comparison ">" term  */
#line 441 "parser.y"
      {
          (yyval.node) = ast_new("Greater", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2319 "parser.tab.c"
    break;

  case 61: /* comparison: comparison ">=" term  */
#line 447 "parser.y"
      {
          (yyval.node) = ast_new("GreaterEqual", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2329 "parser.tab.c"
    break;

  case 62: /* term: factor  */
#line 455 "parser.y"
             { (yyval.node) = (yyvsp[0].node); }
#line 2335 "parser.tab.c"
    break;

  case 63: /* term: term "+" factor  */
#line 457 "parser.y"
      {
          (yyval.node) = ast_new("Add", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2345 "parser.tab.c"
    break;

  case 64: /* term: term "-" factor  */
#line 463 "parser.y"
      {
          (yyval.node) = ast_new("Subtract", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2355 "parser.tab.c"
    break;

  case 65: /* factor: unary  */
#line 471 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 2361 "parser.tab.c"
    break;

  case 66: /* factor: factor "*" unary  */
#line 473 "parser.y"
      {
          (yyval.node) = ast_new("Multiply", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2371 "parser.tab.c"
    break;

  case 67: /* factor: factor "/" unary  */
#line 479 "parser.y"
      {
          (yyval.node) = ast_new("Divide", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2381 "parser.tab.c"
    break;

  case 68: /* factor: factor "%" unary  */
#line 485 "parser.y"
      {
          (yyval.node) = ast_new("Remainder", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2391 "parser.tab.c"
    break;

  case 69: /* unary: call  */
#line 493 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 2397 "parser.tab.c"
    break;

  case 70: /* unary: "!" unary  */
#line 495 "parser.y"
      {
          (yyval.node) = ast_new("Not", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2406 "parser.tab.c"
    break;

  case 71: /* unary: "-" unary  */
#line 500 "parser.y"
      {
          (yyval.node) = ast_new("Negate", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2415 "parser.tab.c"
    break;

  case 72: /* call: primary  */
#line 507 "parser.y"
              { (yyval.node) = (yyvsp[0].node); }
#line 2421 "parser.tab.c"
    break;

  case 73: /* call: call "(" arguments_opt ")"  */
#line 509 "parser.y"
      {
          (yyval.node) = ast_new("Call", NULL);
          ast_add((yyval.node), (yyvsp[-3].node));
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 2431 "parser.tab.c"
    break;

  case 74: /* arguments_opt: %empty  */
#line 517 "parser.y"
                  { (yyval.node) = ast_new("Arguments", NULL); }
#line 2437 "parser.tab.c"
    break;

  case 75: /* arguments_opt: arguments  */
#line 518 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 2443 "parser.tab.c"
    break;

  case 76: /* arguments: expression  */
#line 523 "parser.y"
      {
          (yyval.node) = ast_new("Arguments", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 2452 "parser.tab.c"
    break;

  case 77: /* arguments: arguments "," expression  */
#line 528 "parser.y"
      {
          ast_add((yyvsp[-2].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-2].node);
      }
#line 2461 "parser.tab.c"
    break;

  case 78: /* primary: "identifier"  */
#line 536 "parser.y"
      { (yyval.node) = ast_take_token("Identifier", (yyvsp[0].text)); }
#line 2467 "parser.tab.c"
    break;

  case 79: /* primary: "whole-number literal"  */
#line 538 "parser.y"
      { (yyval.node) = ast_take_token("NumberLiteral", (yyvsp[0].text)); }
#line 2473 "parser.tab.c"
    break;

  case 80: /* primary: "decimal literal"  */
#line 540 "parser.y"
      { (yyval.node) = ast_take_token("DecimalLiteral", (yyvsp[0].text)); }
#line 2479 "parser.tab.c"
    break;

  case 81: /* primary: "text literal"  */
#line 542 "parser.y"
      { (yyval.node) = ast_take_token("TextLiteral", (yyvsp[0].text)); }
#line 2485 "parser.tab.c"
    break;

  case 82: /* primary: "true"  */
#line 544 "parser.y"
      { (yyval.node) = ast_new("BooleanLiteral", "true"); }
#line 2491 "parser.tab.c"
    break;

  case 83: /* primary: "false"  */
#line 546 "parser.y"
      { (yyval.node) = ast_new("BooleanLiteral", "false"); }
#line 2497 "parser.tab.c"
    break;

  case 84: /* primary: "(" expression ")"  */
#line 548 "parser.y"
      {
          (yyval.node) = ast_new("Grouping", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 2506 "parser.tab.c"
    break;


#line 2510 "parser.tab.c"

        default: break;
      }
    if (yychar_backup != yychar)
      YY_LAC_DISCARD ("yychar change");
  }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yyesa, &yyes, &yyes_capacity, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        if (yychar != YYEMPTY)
          YY_LAC_ESTABLISH;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  /* If the stack popping above didn't lose the initial context for the
     current lookahead token, the shift below will for sure.  */
  YY_LAC_DISCARD ("error recovery");

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yyes != yyesa)
    YYSTACK_FREE (yyes);
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 554 "parser.y"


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
