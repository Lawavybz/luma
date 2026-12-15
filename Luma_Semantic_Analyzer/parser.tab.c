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

int yylex(void);
void yyerror(const char *message);
extern int yylineno;

static ASTNode *root_ast = NULL;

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

#line 149 "parser.tab.c"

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
  YYSYMBOL_KW_MAKE = 3,                    /* KW_MAKE  */
  YYSYMBOL_TYPE_NUM = 4,                   /* TYPE_NUM  */
  YYSYMBOL_TYPE_DECIMAL = 5,               /* TYPE_DECIMAL  */
  YYSYMBOL_TYPE_TEXT = 6,                  /* TYPE_TEXT  */
  YYSYMBOL_KW_INPUT = 7,                   /* KW_INPUT  */
  YYSYMBOL_KW_OUTPUT = 8,                  /* KW_OUTPUT  */
  YYSYMBOL_KW_MISSION = 9,                 /* KW_MISSION  */
  YYSYMBOL_KW_WHENEVER = 10,               /* KW_WHENEVER  */
  YYSYMBOL_KW_OTHERWISE = 11,              /* KW_OTHERWISE  */
  YYSYMBOL_KW_REPEAT = 12,                 /* KW_REPEAT  */
  YYSYMBOL_KW_SEND = 13,                   /* KW_SEND  */
  YYSYMBOL_TRUE = 14,                      /* TRUE  */
  YYSYMBOL_FALSE = 15,                     /* FALSE  */
  YYSYMBOL_INVALID = 16,                   /* INVALID  */
  YYSYMBOL_EQUAL = 17,                     /* EQUAL  */
  YYSYMBOL_NOT_EQUAL = 18,                 /* NOT_EQUAL  */
  YYSYMBOL_LESS_EQUAL = 19,                /* LESS_EQUAL  */
  YYSYMBOL_GREATER_EQUAL = 20,             /* GREATER_EQUAL  */
  YYSYMBOL_AND = 21,                       /* AND  */
  YYSYMBOL_OR = 22,                        /* OR  */
  YYSYMBOL_PLUS = 23,                      /* PLUS  */
  YYSYMBOL_MINUS = 24,                     /* MINUS  */
  YYSYMBOL_STAR = 25,                      /* STAR  */
  YYSYMBOL_SLASH = 26,                     /* SLASH  */
  YYSYMBOL_PERCENT = 27,                   /* PERCENT  */
  YYSYMBOL_ASSIGN = 28,                    /* ASSIGN  */
  YYSYMBOL_LESS = 29,                      /* LESS  */
  YYSYMBOL_GREATER = 30,                   /* GREATER  */
  YYSYMBOL_NOT = 31,                       /* NOT  */
  YYSYMBOL_LEFT_PAREN = 32,                /* LEFT_PAREN  */
  YYSYMBOL_RIGHT_PAREN = 33,               /* RIGHT_PAREN  */
  YYSYMBOL_LEFT_BRACE = 34,                /* LEFT_BRACE  */
  YYSYMBOL_RIGHT_BRACE = 35,               /* RIGHT_BRACE  */
  YYSYMBOL_COMMA = 36,                     /* COMMA  */
  YYSYMBOL_SEMICOLON = 37,                 /* SEMICOLON  */
  YYSYMBOL_IDENTIFIER = 38,                /* IDENTIFIER  */
  YYSYMBOL_NUM_LITERAL = 39,               /* NUM_LITERAL  */
  YYSYMBOL_DECIMAL_LITERAL = 40,           /* DECIMAL_LITERAL  */
  YYSYMBOL_TEXT_LITERAL = 41,              /* TEXT_LITERAL  */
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

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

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
#endif /* !defined yyoverflow */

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
#define YYLAST   150

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  43
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  33
/* YYNRULES -- Number of rules.  */
#define YYNRULES  76
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  131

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
       0,   114,   114,   124,   125,   133,   134,   139,   150,   151,
     155,   160,   168,   177,   178,   179,   183,   192,   193,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   214,   221,
     231,   241,   247,   258,   268,   276,   284,   285,   289,   294,
     301,   310,   314,   315,   324,   325,   334,   335,   341,   350,
     351,   357,   363,   369,   378,   379,   385,   394,   395,   401,
     407,   416,   417,   422,   430,   431,   440,   441,   445,   450,
     458,   460,   462,   464,   466,   468,   470
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "KW_MAKE", "TYPE_NUM",
  "TYPE_DECIMAL", "TYPE_TEXT", "KW_INPUT", "KW_OUTPUT", "KW_MISSION",
  "KW_WHENEVER", "KW_OTHERWISE", "KW_REPEAT", "KW_SEND", "TRUE", "FALSE",
  "INVALID", "EQUAL", "NOT_EQUAL", "LESS_EQUAL", "GREATER_EQUAL", "AND",
  "OR", "PLUS", "MINUS", "STAR", "SLASH", "PERCENT", "ASSIGN", "LESS",
  "GREATER", "NOT", "LEFT_PAREN", "RIGHT_PAREN", "LEFT_BRACE",
  "RIGHT_BRACE", "COMMA", "SEMICOLON", "IDENTIFIER", "NUM_LITERAL",
  "DECIMAL_LITERAL", "TEXT_LITERAL", "LOWER_THAN_OTHERWISE", "$accept",
  "program", "declaration_list", "declaration", "mission_decl",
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

#define YYPACT_NINF (-58)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -58,    35,     5,   -58,    22,   -28,    10,    22,    18,    27,
     109,   -58,   -58,    -8,    -8,    -8,   -58,    37,   -58,   -58,
     -58,   -58,   -58,   -58,   -58,   -58,   -58,   -58,   -58,   -58,
     -58,   -58,   -58,    30,    47,    50,     4,    28,    58,   -16,
     -58,    42,   -58,   -58,   -58,   -58,    38,    49,    -8,    52,
      -8,    -8,   -58,   -58,    51,   -58,   -58,    61,    65,    -8,
     -58,    -8,    -8,    -8,    -8,    -8,    -8,    -8,    -8,    -8,
      -8,    -8,    -8,    -8,    -8,    -3,    62,    68,   -58,    60,
      75,    76,   -58,   -58,   -58,   -58,    54,    50,     4,    28,
      28,    58,    58,    58,    58,   -16,   -16,   -58,   -58,   -58,
     -58,    77,    79,    -8,   -58,    83,    84,    22,   104,   104,
     -58,   -58,    -8,    85,   -58,   -58,    80,    89,   -58,    88,
      87,   -58,   -58,   -58,    93,    22,   -58,   104,   -58,   -58,
     -58
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     2,     1,     0,     0,     0,     0,     0,     0,
       0,    74,    75,     0,     0,     0,    17,    70,    71,    72,
      73,     4,     5,    27,     6,    19,    20,    21,    22,    23,
      24,    25,    26,     0,    41,    42,    44,    46,    49,    54,
      57,    61,    64,    13,    14,    15,     0,     0,    36,     0,
       0,     0,    39,    70,     0,    63,    62,     0,     0,     0,
      40,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    66,     0,     0,     0,    37,     0,
       0,     0,    38,    76,    16,    18,     0,    43,    45,    47,
      48,    51,    53,    50,    52,    55,    56,    58,    59,    60,
      68,     0,    67,     0,    29,     0,     0,     8,     0,     0,
      30,    65,     0,     0,    34,    35,     0,     9,    10,     0,
      31,    33,    69,    28,     0,     0,    12,     0,     7,    11,
      32
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -58,   -58,   -58,   -58,   -58,   -58,   -58,     6,    59,     8,
     -58,   -57,   -58,   -58,   -58,   -58,   -58,   -58,   -58,   -58,
     -58,   -10,   -58,    69,    67,    20,   -12,    16,   -11,   -58,
     -58,   -58,   -58
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     1,     2,    21,    22,   116,   117,   118,   119,    23,
      58,    24,    25,    26,    27,    28,    29,    30,    77,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
     101,   102,    42
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      54,    85,    55,    56,    47,    57,    11,    12,     4,    71,
      72,    73,     5,     6,     7,     8,    13,     9,    10,    11,
      12,    63,    64,    14,    15,   103,    43,    44,    45,    13,
      53,    18,    19,    20,   104,     3,    14,    15,    78,    16,
      80,    81,    48,    17,    18,    19,    20,    65,    66,    86,
      50,   120,   121,    91,    92,    93,    94,    67,    68,    51,
      97,    98,    99,    46,   100,    59,    49,    60,     4,    61,
     130,    62,     5,     6,    74,     8,    75,     9,    10,    11,
      12,    69,    70,    89,    90,    95,    96,    76,    82,    13,
      79,   110,   107,   113,    83,   105,    14,    15,   127,    16,
      84,   106,   122,    17,    18,    19,    20,     4,   108,   109,
     111,     5,     6,   124,     8,   112,     9,    10,    11,    12,
     114,   115,   123,    11,    12,   125,   126,    16,    13,    88,
      87,   129,   128,    13,     0,    14,    15,     0,    16,     0,
      14,    15,    17,    18,    19,    20,    52,    53,    18,    19,
      20
};

static const yytype_int8 yycheck[] =
{
      10,    58,    13,    14,    32,    15,    14,    15,     3,    25,
      26,    27,     7,     8,     9,    10,    24,    12,    13,    14,
      15,    17,    18,    31,    32,    28,     4,     5,     6,    24,
      38,    39,    40,    41,    37,     0,    31,    32,    48,    34,
      50,    51,    32,    38,    39,    40,    41,    19,    20,    59,
      32,   108,   109,    65,    66,    67,    68,    29,    30,    32,
      71,    72,    73,     4,    74,    28,     7,    37,     3,    22,
     127,    21,     7,     8,    32,    10,    38,    12,    13,    14,
      15,    23,    24,    63,    64,    69,    70,    38,    37,    24,
      38,    37,    32,   103,    33,    33,    31,    32,    11,    34,
      35,    33,   112,    38,    39,    40,    41,     3,    33,    33,
      33,     7,     8,    33,    10,    36,    12,    13,    14,    15,
      37,    37,    37,    14,    15,    36,    38,    34,    24,    62,
      61,   125,   124,    24,    -1,    31,    32,    -1,    34,    -1,
      31,    32,    38,    39,    40,    41,    37,    38,    39,    40,
      41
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
      32,    32,    37,    38,    64,    71,    71,    64,    53,    28,
      37,    22,    21,    17,    18,    19,    20,    29,    30,    23,
      24,    25,    26,    27,    32,    38,    38,    61,    64,    38,
      64,    64,    37,    33,    35,    54,    64,    66,    67,    68,
      68,    69,    69,    69,    69,    70,    70,    71,    71,    71,
      64,    73,    74,    28,    37,    33,    33,    32,    33,    33,
      37,    33,    36,    64,    37,    37,    48,    49,    50,    51,
      54,    54,    64,    37,    33,    36,    38,    11,    52,    50,
      54
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    43,    44,    45,    45,    46,    46,    47,    48,    48,
      49,    49,    50,    51,    51,    51,    52,    53,    53,    54,
      54,    54,    54,    54,    54,    54,    54,    54,    55,    55,
      56,    57,    57,    58,    59,    60,    61,    61,    62,    62,
      63,    64,    65,    65,    66,    66,    67,    67,    67,    68,
      68,    68,    68,    68,    69,    69,    69,    70,    70,    70,
      70,    71,    71,    71,    72,    72,    73,    73,    74,    74,
      75,    75,    75,    75,    75,    75,    75
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     7,     0,     1,
       1,     3,     2,     1,     1,     1,     3,     0,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     6,     4,
       4,     5,     7,     5,     5,     5,     0,     1,     3,     2,
       2,     1,     1,     3,     1,     3,     1,     3,     3,     1,
       3,     3,     3,     3,     1,     3,     3,     1,     3,     3,
       3,     1,     2,     2,     1,     4,     0,     1,     1,     3,
       1,     1,     1,     1,     1,     1,     3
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

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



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
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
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
  switch (yyn)
    {
  case 2: /* program: declaration_list  */
#line 115 "parser.y"
      {
          (yyval.node) = ast_new("Program", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
          root_ast = (yyval.node);
      }
#line 1314 "parser.tab.c"
    break;

  case 3: /* declaration_list: %empty  */
#line 124 "parser.y"
      { (yyval.node) = ast_new("Declarations", NULL); }
#line 1320 "parser.tab.c"
    break;

  case 4: /* declaration_list: declaration_list declaration  */
#line 126 "parser.y"
      {
          ast_add((yyvsp[-1].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-1].node);
      }
#line 1329 "parser.tab.c"
    break;

  case 5: /* declaration: mission_decl  */
#line 133 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1335 "parser.tab.c"
    break;

  case 6: /* declaration: statement  */
#line 134 "parser.y"
                   { (yyval.node) = (yyvsp[0].node); }
#line 1341 "parser.tab.c"
    break;

  case 7: /* mission_decl: KW_MISSION type_spec IDENTIFIER LEFT_PAREN params_opt RIGHT_PAREN block  */
#line 140 "parser.y"
      {
          (yyval.node) = ast_new("MissionDecl", NULL);
          ast_add((yyval.node), (yyvsp[-5].node)); /* Return type */
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-4].text)));
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1353 "parser.tab.c"
    break;

  case 8: /* params_opt: %empty  */
#line 150 "parser.y"
                  { (yyval.node) = ast_new("Parameters", NULL); }
#line 1359 "parser.tab.c"
    break;

  case 9: /* params_opt: param_list  */
#line 151 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1365 "parser.tab.c"
    break;

  case 10: /* param_list: param  */
#line 156 "parser.y"
      {
          (yyval.node) = ast_new("Parameters", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1374 "parser.tab.c"
    break;

  case 11: /* param_list: param_list COMMA param  */
#line 161 "parser.y"
      {
          ast_add((yyvsp[-2].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-2].node);
      }
#line 1383 "parser.tab.c"
    break;

  case 12: /* param: type_spec IDENTIFIER  */
#line 169 "parser.y"
      {
          (yyval.node) = ast_new("Parameter", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[0].text)));
      }
#line 1393 "parser.tab.c"
    break;

  case 13: /* type_spec: TYPE_NUM  */
#line 177 "parser.y"
                   { (yyval.node) = ast_new("Type", "num"); }
#line 1399 "parser.tab.c"
    break;

  case 14: /* type_spec: TYPE_DECIMAL  */
#line 178 "parser.y"
                   { (yyval.node) = ast_new("Type", "decimal"); }
#line 1405 "parser.tab.c"
    break;

  case 15: /* type_spec: TYPE_TEXT  */
#line 179 "parser.y"
                   { (yyval.node) = ast_new("Type", "text"); }
#line 1411 "parser.tab.c"
    break;

  case 16: /* block: LEFT_BRACE statement_list RIGHT_BRACE  */
#line 184 "parser.y"
      {
          (yyval.node) = ast_new("Block", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1420 "parser.tab.c"
    break;

  case 17: /* statement_list: %empty  */
#line 192 "parser.y"
      { (yyval.node) = ast_new("Statements", NULL); }
#line 1426 "parser.tab.c"
    break;

  case 18: /* statement_list: statement_list statement  */
#line 194 "parser.y"
      {
          ast_add((yyvsp[-1].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-1].node);
      }
#line 1435 "parser.tab.c"
    break;

  case 19: /* statement: var_decl  */
#line 201 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1441 "parser.tab.c"
    break;

  case 20: /* statement: assign_stmt  */
#line 202 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1447 "parser.tab.c"
    break;

  case 21: /* statement: if_stmt  */
#line 203 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1453 "parser.tab.c"
    break;

  case 22: /* statement: repeat_stmt  */
#line 204 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1459 "parser.tab.c"
    break;

  case 23: /* statement: input_stmt  */
#line 205 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1465 "parser.tab.c"
    break;

  case 24: /* statement: output_stmt  */
#line 206 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1471 "parser.tab.c"
    break;

  case 25: /* statement: send_stmt  */
#line 207 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1477 "parser.tab.c"
    break;

  case 26: /* statement: expr_stmt  */
#line 208 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1483 "parser.tab.c"
    break;

  case 27: /* statement: block  */
#line 209 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1489 "parser.tab.c"
    break;

  case 28: /* var_decl: KW_MAKE type_spec IDENTIFIER ASSIGN expression SEMICOLON  */
#line 215 "parser.y"
      {
          (yyval.node) = ast_new("VarDecl", NULL);
          ast_add((yyval.node), (yyvsp[-4].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-3].text)));
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1500 "parser.tab.c"
    break;

  case 29: /* var_decl: KW_MAKE type_spec IDENTIFIER SEMICOLON  */
#line 222 "parser.y"
      {
          (yyval.node) = ast_new("VarDecl", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-1].text)));
      }
#line 1510 "parser.tab.c"
    break;

  case 30: /* assign_stmt: IDENTIFIER ASSIGN expression SEMICOLON  */
#line 232 "parser.y"
      {
          (yyval.node) = ast_new("Assign", NULL);
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-3].text)));
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1520 "parser.tab.c"
    break;

  case 31: /* if_stmt: KW_WHENEVER LEFT_PAREN expression RIGHT_PAREN statement  */
#line 242 "parser.y"
      {
          (yyval.node) = ast_new("Whenever", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1530 "parser.tab.c"
    break;

  case 32: /* if_stmt: KW_WHENEVER LEFT_PAREN expression RIGHT_PAREN statement KW_OTHERWISE statement  */
#line 248 "parser.y"
      {
          (yyval.node) = ast_new("WheneverOtherwise", NULL);
          ast_add((yyval.node), (yyvsp[-4].node));
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1541 "parser.tab.c"
    break;

  case 33: /* repeat_stmt: KW_REPEAT LEFT_PAREN expression RIGHT_PAREN statement  */
#line 259 "parser.y"
      {
          (yyval.node) = ast_new("Repeat", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1551 "parser.tab.c"
    break;

  case 34: /* input_stmt: KW_INPUT LEFT_PAREN IDENTIFIER RIGHT_PAREN SEMICOLON  */
#line 269 "parser.y"
      {
          (yyval.node) = ast_new("Input", NULL);
          ast_add((yyval.node), ast_take_token("Identifier", (yyvsp[-2].text)));
      }
#line 1560 "parser.tab.c"
    break;

  case 35: /* output_stmt: KW_OUTPUT LEFT_PAREN expression_opt RIGHT_PAREN SEMICOLON  */
#line 277 "parser.y"
      {
          (yyval.node) = ast_new("Output", NULL);
          if ((yyvsp[-2].node) != NULL) ast_add((yyval.node), (yyvsp[-2].node));
      }
#line 1569 "parser.tab.c"
    break;

  case 36: /* expression_opt: %empty  */
#line 284 "parser.y"
                  { (yyval.node) = NULL; }
#line 1575 "parser.tab.c"
    break;

  case 37: /* expression_opt: expression  */
#line 285 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 1581 "parser.tab.c"
    break;

  case 38: /* send_stmt: KW_SEND expression SEMICOLON  */
#line 290 "parser.y"
      {
          (yyval.node) = ast_new("Send", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1590 "parser.tab.c"
    break;

  case 39: /* send_stmt: KW_SEND SEMICOLON  */
#line 295 "parser.y"
      {
          (yyval.node) = ast_new("Send", NULL);
      }
#line 1598 "parser.tab.c"
    break;

  case 40: /* expr_stmt: expression SEMICOLON  */
#line 302 "parser.y"
      {
          (yyval.node) = ast_new("ExprStmt", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1607 "parser.tab.c"
    break;

  case 41: /* expression: logic_or  */
#line 310 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 1613 "parser.tab.c"
    break;

  case 42: /* logic_or: logic_and  */
#line 314 "parser.y"
                { (yyval.node) = (yyvsp[0].node); }
#line 1619 "parser.tab.c"
    break;

  case 43: /* logic_or: logic_or OR logic_and  */
#line 316 "parser.y"
      {
          (yyval.node) = ast_new("Or", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1629 "parser.tab.c"
    break;

  case 44: /* logic_and: equality  */
#line 324 "parser.y"
               { (yyval.node) = (yyvsp[0].node); }
#line 1635 "parser.tab.c"
    break;

  case 45: /* logic_and: logic_and AND equality  */
#line 326 "parser.y"
      {
          (yyval.node) = ast_new("And", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1645 "parser.tab.c"
    break;

  case 46: /* equality: comparison  */
#line 334 "parser.y"
                 { (yyval.node) = (yyvsp[0].node); }
#line 1651 "parser.tab.c"
    break;

  case 47: /* equality: equality EQUAL comparison  */
#line 336 "parser.y"
      {
          (yyval.node) = ast_new("Equal", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1661 "parser.tab.c"
    break;

  case 48: /* equality: equality NOT_EQUAL comparison  */
#line 342 "parser.y"
      {
          (yyval.node) = ast_new("NotEqual", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1671 "parser.tab.c"
    break;

  case 49: /* comparison: term  */
#line 350 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1677 "parser.tab.c"
    break;

  case 50: /* comparison: comparison LESS term  */
#line 352 "parser.y"
      {
          (yyval.node) = ast_new("Less", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1687 "parser.tab.c"
    break;

  case 51: /* comparison: comparison LESS_EQUAL term  */
#line 358 "parser.y"
      {
          (yyval.node) = ast_new("LessEqual", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1697 "parser.tab.c"
    break;

  case 52: /* comparison: comparison GREATER term  */
#line 364 "parser.y"
      {
          (yyval.node) = ast_new("Greater", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1707 "parser.tab.c"
    break;

  case 53: /* comparison: comparison GREATER_EQUAL term  */
#line 370 "parser.y"
      {
          (yyval.node) = ast_new("GreaterEqual", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1717 "parser.tab.c"
    break;

  case 54: /* term: factor  */
#line 378 "parser.y"
             { (yyval.node) = (yyvsp[0].node); }
#line 1723 "parser.tab.c"
    break;

  case 55: /* term: term PLUS factor  */
#line 380 "parser.y"
      {
          (yyval.node) = ast_new("Add", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1733 "parser.tab.c"
    break;

  case 56: /* term: term MINUS factor  */
#line 386 "parser.y"
      {
          (yyval.node) = ast_new("Subtract", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1743 "parser.tab.c"
    break;

  case 57: /* factor: unary  */
#line 394 "parser.y"
            { (yyval.node) = (yyvsp[0].node); }
#line 1749 "parser.tab.c"
    break;

  case 58: /* factor: factor STAR unary  */
#line 396 "parser.y"
      {
          (yyval.node) = ast_new("Multiply", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1759 "parser.tab.c"
    break;

  case 59: /* factor: factor SLASH unary  */
#line 402 "parser.y"
      {
          (yyval.node) = ast_new("Divide", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1769 "parser.tab.c"
    break;

  case 60: /* factor: factor PERCENT unary  */
#line 408 "parser.y"
      {
          (yyval.node) = ast_new("Remainder", NULL);
          ast_add((yyval.node), (yyvsp[-2].node));
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1779 "parser.tab.c"
    break;

  case 61: /* unary: call  */
#line 416 "parser.y"
           { (yyval.node) = (yyvsp[0].node); }
#line 1785 "parser.tab.c"
    break;

  case 62: /* unary: NOT unary  */
#line 418 "parser.y"
      {
          (yyval.node) = ast_new("Not", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1794 "parser.tab.c"
    break;

  case 63: /* unary: MINUS unary  */
#line 423 "parser.y"
      {
          (yyval.node) = ast_new("Negate", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1803 "parser.tab.c"
    break;

  case 64: /* call: primary  */
#line 430 "parser.y"
              { (yyval.node) = (yyvsp[0].node); }
#line 1809 "parser.tab.c"
    break;

  case 65: /* call: call LEFT_PAREN arguments_opt RIGHT_PAREN  */
#line 432 "parser.y"
      {
          (yyval.node) = ast_new("Call", NULL);
          ast_add((yyval.node), (yyvsp[-3].node));
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1819 "parser.tab.c"
    break;

  case 66: /* arguments_opt: %empty  */
#line 440 "parser.y"
                  { (yyval.node) = ast_new("Arguments", NULL); }
#line 1825 "parser.tab.c"
    break;

  case 67: /* arguments_opt: arguments  */
#line 441 "parser.y"
                  { (yyval.node) = (yyvsp[0].node); }
#line 1831 "parser.tab.c"
    break;

  case 68: /* arguments: expression  */
#line 446 "parser.y"
      {
          (yyval.node) = ast_new("Arguments", NULL);
          ast_add((yyval.node), (yyvsp[0].node));
      }
#line 1840 "parser.tab.c"
    break;

  case 69: /* arguments: arguments COMMA expression  */
#line 451 "parser.y"
      {
          ast_add((yyvsp[-2].node), (yyvsp[0].node));
          (yyval.node) = (yyvsp[-2].node);
      }
#line 1849 "parser.tab.c"
    break;

  case 70: /* primary: IDENTIFIER  */
#line 459 "parser.y"
      { (yyval.node) = ast_take_token("Identifier", (yyvsp[0].text)); }
#line 1855 "parser.tab.c"
    break;

  case 71: /* primary: NUM_LITERAL  */
#line 461 "parser.y"
      { (yyval.node) = ast_take_token("NumberLiteral", (yyvsp[0].text)); }
#line 1861 "parser.tab.c"
    break;

  case 72: /* primary: DECIMAL_LITERAL  */
#line 463 "parser.y"
      { (yyval.node) = ast_take_token("DecimalLiteral", (yyvsp[0].text)); }
#line 1867 "parser.tab.c"
    break;

  case 73: /* primary: TEXT_LITERAL  */
#line 465 "parser.y"
      { (yyval.node) = ast_take_token("TextLiteral", (yyvsp[0].text)); }
#line 1873 "parser.tab.c"
    break;

  case 74: /* primary: TRUE  */
#line 467 "parser.y"
      { (yyval.node) = ast_new("BooleanLiteral", "true"); }
#line 1879 "parser.tab.c"
    break;

  case 75: /* primary: FALSE  */
#line 469 "parser.y"
      { (yyval.node) = ast_new("BooleanLiteral", "false"); }
#line 1885 "parser.tab.c"
    break;

  case 76: /* primary: LEFT_PAREN expression RIGHT_PAREN  */
#line 471 "parser.y"
      {
          (yyval.node) = ast_new("Grouping", NULL);
          ast_add((yyval.node), (yyvsp[-1].node));
      }
#line 1894 "parser.tab.c"
    break;


#line 1898 "parser.tab.c"

      default: break;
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
      yyerror (YY_("syntax error"));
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

  return yyresult;
}

#line 477 "parser.y"


void yyerror(const char *message)
{
    fprintf(stderr, "Syntax error at line %d: %s\n", yylineno, message);
}

int main(void)
{
    int status = yyparse();
    if (status == 0 && root_ast != NULL) {
        puts("Syntax tree:");
        ast_print(root_ast, 0);
        puts("");
        status = semantic_analyze(root_ast);
        ast_free(root_ast);
    }
    return status;
}
