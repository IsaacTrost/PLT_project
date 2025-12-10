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
#line 4 "parser.y"

#include <vector>
#include <string>
#include "astnode.hpp"
#include "exception.hpp"

#define YYDEBUG 1

void yyerror(ASTNode** root, const char* s);
extern int yylex();

#line 83 "parser.tab.cpp"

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

#include "parser.tab.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_FLOAT_LITERAL = 3,              /* FLOAT_LITERAL  */
  YYSYMBOL_INTEGER_LITERAL = 4,            /* INTEGER_LITERAL  */
  YYSYMBOL_BOOL_LITERAL = 5,               /* BOOL_LITERAL  */
  YYSYMBOL_IDENTIFIER = 6,                 /* IDENTIFIER  */
  YYSYMBOL_FUNC_KEYWORD = 7,               /* FUNC_KEYWORD  */
  YYSYMBOL_VAR_KEYWORD = 8,                /* VAR_KEYWORD  */
  YYSYMBOL_LET_KEYWORD = 9,                /* LET_KEYWORD  */
  YYSYMBOL_IF_KEYWORD = 10,                /* IF_KEYWORD  */
  YYSYMBOL_ELSE_KEYWORD = 11,              /* ELSE_KEYWORD  */
  YYSYMBOL_WHILE_KEYWORD = 12,             /* WHILE_KEYWORD  */
  YYSYMBOL_PRINT_KEYWORD = 13,             /* PRINT_KEYWORD  */
  YYSYMBOL_RETURN_KEYWORD = 14,            /* RETURN_KEYWORD  */
  YYSYMBOL_INT_KEYWORD = 15,               /* INT_KEYWORD  */
  YYSYMBOL_FLOAT_KEYWORD = 16,             /* FLOAT_KEYWORD  */
  YYSYMBOL_BOOL_KEYWORD = 17,              /* BOOL_KEYWORD  */
  YYSYMBOL_ASSIGN_OP = 18,                 /* ASSIGN_OP  */
  YYSYMBOL_EQUAL_OP = 19,                  /* EQUAL_OP  */
  YYSYMBOL_NEQ_OP = 20,                    /* NEQ_OP  */
  YYSYMBOL_LT_OP = 21,                     /* LT_OP  */
  YYSYMBOL_GT_OP = 22,                     /* GT_OP  */
  YYSYMBOL_LEQ_OP = 23,                    /* LEQ_OP  */
  YYSYMBOL_GEQ_OP = 24,                    /* GEQ_OP  */
  YYSYMBOL_PLUS_OP = 25,                   /* PLUS_OP  */
  YYSYMBOL_MINUS_OP = 26,                  /* MINUS_OP  */
  YYSYMBOL_MULTIPLY_OP = 27,               /* MULTIPLY_OP  */
  YYSYMBOL_DIVIDE_OP = 28,                 /* DIVIDE_OP  */
  YYSYMBOL_LPAREN_DELIMITER = 29,          /* LPAREN_DELIMITER  */
  YYSYMBOL_RPAREN_DELIMITER = 30,          /* RPAREN_DELIMITER  */
  YYSYMBOL_LBRACE_DELIMITER = 31,          /* LBRACE_DELIMITER  */
  YYSYMBOL_RBRACE_DELIMITER = 32,          /* RBRACE_DELIMITER  */
  YYSYMBOL_SEMI_DELIMITER = 33,            /* SEMI_DELIMITER  */
  YYSYMBOL_COMMA_DELIMITER = 34,           /* COMMA_DELIMITER  */
  YYSYMBOL_COLON_DELIMITER = 35,           /* COLON_DELIMITER  */
  YYSYMBOL_END_OF_FILE = 36,               /* END_OF_FILE  */
  YYSYMBOL_UMINUS = 37,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 38,                  /* $accept  */
  YYSYMBOL_program = 39,                   /* program  */
  YYSYMBOL_decl_list = 40,                 /* decl_list  */
  YYSYMBOL_decl = 41,                      /* decl  */
  YYSYMBOL_type = 42,                      /* type  */
  YYSYMBOL_function_dec = 43,              /* function_dec  */
  YYSYMBOL_block = 44,                     /* block  */
  YYSYMBOL_code_item_list = 45,            /* code_item_list  */
  YYSYMBOL_code_item = 46,                 /* code_item  */
  YYSYMBOL_param_list = 47,                /* param_list  */
  YYSYMBOL_param = 48,                     /* param  */
  YYSYMBOL_declaration = 49,               /* declaration  */
  YYSYMBOL_variable_dec = 50,              /* variable_dec  */
  YYSYMBOL_expr = 51,                      /* expr  */
  YYSYMBOL_literal = 52,                   /* literal  */
  YYSYMBOL_binary_expr = 53,               /* binary_expr  */
  YYSYMBOL_unary_expr = 54,                /* unary_expr  */
  YYSYMBOL_identifier_expr = 55,           /* identifier_expr  */
  YYSYMBOL_function_call_expr = 56,        /* function_call_expr  */
  YYSYMBOL_expr_list = 57,                 /* expr_list  */
  YYSYMBOL_statement = 58,                 /* statement  */
  YYSYMBOL_print_stmt = 59,                /* print_stmt  */
  YYSYMBOL_assignment_stmt = 60,           /* assignment_stmt  */
  YYSYMBOL_if_stmt = 61,                   /* if_stmt  */
  YYSYMBOL_while_stmt = 62,                /* while_stmt  */
  YYSYMBOL_return_stmt = 63                /* return_stmt  */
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
typedef yytype_int8 yy_state_t;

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
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  12
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   182

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  38
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  26
/* YYNRULES -- Number of rules.  */
#define YYNRULES  58
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  114

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   292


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
      35,    36,    37
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   106,   106,   115,   119,   125,   128,   133,   135,   137,
     142,   151,   156,   159,   165,   168,   174,   177,   181,   188,
     196,   199,   205,   211,   219,   222,   225,   228,   231,   236,
     241,   246,   253,   259,   265,   271,   277,   283,   289,   295,
     301,   307,   315,   323,   329,   337,   341,   345,   351,   354,
     357,   360,   363,   368,   374,   381,   387,   395,   402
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
  "\"end of file\"", "error", "\"invalid token\"", "FLOAT_LITERAL",
  "INTEGER_LITERAL", "BOOL_LITERAL", "IDENTIFIER", "FUNC_KEYWORD",
  "VAR_KEYWORD", "LET_KEYWORD", "IF_KEYWORD", "ELSE_KEYWORD",
  "WHILE_KEYWORD", "PRINT_KEYWORD", "RETURN_KEYWORD", "INT_KEYWORD",
  "FLOAT_KEYWORD", "BOOL_KEYWORD", "ASSIGN_OP", "EQUAL_OP", "NEQ_OP",
  "LT_OP", "GT_OP", "LEQ_OP", "GEQ_OP", "PLUS_OP", "MINUS_OP",
  "MULTIPLY_OP", "DIVIDE_OP", "LPAREN_DELIMITER", "RPAREN_DELIMITER",
  "LBRACE_DELIMITER", "RBRACE_DELIMITER", "SEMI_DELIMITER",
  "COMMA_DELIMITER", "COLON_DELIMITER", "END_OF_FILE", "UMINUS", "$accept",
  "program", "decl_list", "decl", "type", "function_dec", "block",
  "code_item_list", "code_item", "param_list", "param", "declaration",
  "variable_dec", "expr", "literal", "binary_expr", "unary_expr",
  "identifier_expr", "function_call_expr", "expr_list", "statement",
  "print_stmt", "assignment_stmt", "if_stmt", "while_stmt", "return_stmt", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-103)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      35,     0,     3,     6,    18,    -6,  -103,  -103,  -103,    17,
      13,    15,  -103,  -103,  -103,    45,    47,    47,    21,   -23,
    -103,  -103,  -103,  -103,    61,    62,    47,    46,    45,    10,
      10,  -103,    47,  -103,  -103,  -103,  -103,    53,    10,    50,
    -103,  -103,  -103,  -103,  -103,    65,    -2,    10,  -103,    10,
      10,    10,    10,    10,    10,    10,    10,    10,    10,  -103,
    -103,  -103,  -103,   146,    11,   154,   154,    33,    33,    33,
      33,    26,    26,  -103,  -103,    25,  -103,    10,    76,    66,
      67,    68,    10,  -103,  -103,  -103,  -103,  -103,  -103,  -103,
    -103,  -103,  -103,  -103,   146,    10,    10,    10,    10,    80,
      95,   110,   122,   134,  -103,  -103,    -2,    -2,    77,    98,
    -103,  -103,    -2,  -103
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     0,     0,     4,     5,     6,     0,
       0,     0,     1,     2,     3,    16,     0,     0,     0,     0,
      18,     7,     8,     9,     0,     0,     0,     0,     0,     0,
       0,    19,     0,    17,    29,    30,    31,    43,     0,     0,
      24,    25,    26,    27,    28,     0,     0,    47,    42,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    22,
      23,    12,    10,    46,     0,    40,    41,    36,    37,    38,
      39,    32,    33,    34,    35,     0,    44,     0,     0,     0,
       0,     0,     0,    11,    21,    13,    15,    20,    14,    48,
      49,    50,    51,    52,    45,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    58,    54,     0,     0,     0,    55,
      57,    53,     0,    56
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -103,  -103,  -103,   106,    23,    37,  -102,  -103,  -103,  -103,
      96,  -103,    51,   -30,  -103,  -103,  -103,  -103,  -103,  -103,
    -103,  -103,  -103,  -103,  -103,  -103
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,     4,     5,     6,    24,     7,    62,    75,    85,    19,
      20,    86,     8,    39,    40,    41,    42,    43,    44,    64,
      88,    89,    90,    91,    92,    93
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      45,     1,     2,     3,   109,   110,     9,    27,    48,    10,
     113,    28,    11,    34,    35,    36,    37,    63,    12,    65,
      66,    67,    68,    69,    70,    71,    72,    73,    74,    61,
      13,    78,     1,     2,     3,    79,    38,    80,    81,    82,
      25,    76,     1,     2,     3,    77,    15,    94,    16,    31,
      17,    18,    99,    57,    58,    46,    26,    83,    55,    56,
      57,    58,    21,    22,    23,   100,   101,   102,   103,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    29,
      30,    32,    47,    59,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    95,    96,    97,    98,    60,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,   112,
     111,    14,    84,   104,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    33,     0,    87,     0,   105,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,     0,
     106,    49,    50,    51,    52,    53,    54,    55,    56,    57,
      58,     0,   107,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,     0,   108,    49,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    51,    52,    53,    54,    55,
      56,    57,    58
};

static const yytype_int8 yycheck[] =
{
      30,     7,     8,     9,   106,   107,     6,    30,    38,     6,
     112,    34,     6,     3,     4,     5,     6,    47,     0,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    31,
      36,     6,     7,     8,     9,    10,    26,    12,    13,    14,
      17,    30,     7,     8,     9,    34,    29,    77,    35,    26,
      35,     6,    82,    27,    28,    32,    35,    32,    25,    26,
      27,    28,    15,    16,    17,    95,    96,    97,    98,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    18,
      18,    35,    29,    33,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    18,    29,    29,    29,    33,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    11,
      33,     5,    75,    33,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    28,    -1,    75,    -1,    33,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    -1,
      30,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    -1,    30,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    -1,    30,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    21,    22,    23,    24,    25,
      26,    27,    28
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     7,     8,     9,    39,    40,    41,    43,    50,     6,
       6,     6,     0,    36,    41,    29,    35,    35,     6,    47,
      48,    15,    16,    17,    42,    42,    35,    30,    34,    18,
      18,    42,    35,    48,     3,     4,     5,     6,    26,    51,
      52,    53,    54,    55,    56,    51,    42,    29,    51,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    33,
      33,    31,    44,    51,    57,    51,    51,    51,    51,    51,
      51,    51,    51,    51,    51,    45,    30,    34,     6,    10,
      12,    13,    14,    32,    43,    46,    49,    50,    58,    59,
      60,    61,    62,    63,    51,    18,    29,    29,    29,    51,
      51,    51,    51,    51,    33,    33,    30,    30,    30,    44,
      44,    33,    11,    44
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    38,    39,    40,    40,    41,    41,    42,    42,    42,
      43,    44,    45,    45,    46,    46,    47,    47,    47,    48,
      49,    49,    50,    50,    51,    51,    51,    51,    51,    52,
      52,    52,    53,    53,    53,    53,    53,    53,    53,    53,
      53,    53,    54,    55,    56,    57,    57,    57,    58,    58,
      58,    58,    58,    59,    60,    61,    61,    62,    63
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     2,     1,     1,     1,     1,     1,     1,
       8,     3,     0,     2,     1,     1,     0,     3,     1,     3,
       1,     1,     7,     7,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     1,     4,     3,     1,     0,     1,     1,
       1,     1,     1,     5,     4,     5,     7,     5,     3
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
        yyerror (root, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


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


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location, root); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, ASTNode** root)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  YY_USE (root);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp, ASTNode** root)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp, root);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule, ASTNode** root)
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
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]), root);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule, root); \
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
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp, ASTNode** root)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  YY_USE (root);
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
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (ASTNode** root)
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

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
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
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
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
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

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
      yyerror_range[1] = yylloc;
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
  *++yylsp = yylloc;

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

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: decl_list END_OF_FILE  */
#line 106 "parser.y"
                            {
        ProgramNode* ast = new ProgramNode();
        for (auto& decl : *(yyvsp[-1].decl_list))
            ast->addDecl(decl);
        *root = ast;
        (yyval.program) = ast;
    }
#line 1347 "parser.tab.cpp"
    break;

  case 3: /* decl_list: decl_list decl  */
#line 115 "parser.y"
                     {
        (yyval.decl_list) = (yyvsp[-1].decl_list);
        (yyval.decl_list)->push_back((yyvsp[0].decl));
    }
#line 1356 "parser.tab.cpp"
    break;

  case 4: /* decl_list: decl  */
#line 119 "parser.y"
           {
        (yyval.decl_list) = new std::vector<DeclNode*>;
        (yyval.decl_list)->push_back((yyvsp[0].decl));
    }
#line 1365 "parser.tab.cpp"
    break;

  case 5: /* decl: function_dec  */
#line 125 "parser.y"
                   {
        (yyval.decl) = (yyvsp[0].function_dec);
    }
#line 1373 "parser.tab.cpp"
    break;

  case 6: /* decl: variable_dec  */
#line 128 "parser.y"
                   {
        (yyval.decl) = (yyvsp[0].variable_dec);
    }
#line 1381 "parser.tab.cpp"
    break;

  case 7: /* type: INT_KEYWORD  */
#line 133 "parser.y"
                   {
    (yyval.type) = DataType::INT;
}
#line 1389 "parser.tab.cpp"
    break;

  case 8: /* type: FLOAT_KEYWORD  */
#line 135 "parser.y"
                  {
    (yyval.type) = DataType::FLOAT;
}
#line 1397 "parser.tab.cpp"
    break;

  case 9: /* type: BOOL_KEYWORD  */
#line 137 "parser.y"
                 {
    (yyval.type) = DataType::BOOL;
}
#line 1405 "parser.tab.cpp"
    break;

  case 10: /* function_dec: FUNC_KEYWORD IDENTIFIER LPAREN_DELIMITER param_list RPAREN_DELIMITER COLON_DELIMITER type block  */
#line 142 "parser.y"
                                                                                                      {
        (yyval.function_dec) = new FunDecNode();
        (yyval.function_dec)->name = (yyvsp[-6].text);
        (yyval.function_dec)->param_list = (yyvsp[-4].param_list);
        (yyval.function_dec)->type = (yyvsp[-1].type);
        (yyval.function_dec)->code = (yyvsp[0].code_item_list);
    }
#line 1417 "parser.tab.cpp"
    break;

  case 11: /* block: LBRACE_DELIMITER code_item_list RBRACE_DELIMITER  */
#line 151 "parser.y"
                                                       {
        (yyval.code_item_list) = (yyvsp[-1].code_item_list);
    }
#line 1425 "parser.tab.cpp"
    break;

  case 12: /* code_item_list: %empty  */
#line 156 "parser.y"
              {
        (yyval.code_item_list) = new std::vector<CodeItemNode*>();
    }
#line 1433 "parser.tab.cpp"
    break;

  case 13: /* code_item_list: code_item_list code_item  */
#line 159 "parser.y"
                               {
        (yyval.code_item_list) = (yyvsp[-1].code_item_list);
        (yyval.code_item_list)->push_back((yyvsp[0].code_item));
    }
#line 1442 "parser.tab.cpp"
    break;

  case 14: /* code_item: statement  */
#line 165 "parser.y"
                {
        (yyval.code_item) = (yyvsp[0].statement);
    }
#line 1450 "parser.tab.cpp"
    break;

  case 15: /* code_item: declaration  */
#line 168 "parser.y"
                  {
        (yyval.code_item) = (yyvsp[0].decl);
    }
#line 1458 "parser.tab.cpp"
    break;

  case 16: /* param_list: %empty  */
#line 174 "parser.y"
             {
        (yyval.param_list) = new std::vector<ParamNode*>();
    }
#line 1466 "parser.tab.cpp"
    break;

  case 17: /* param_list: param_list COMMA_DELIMITER param  */
#line 177 "parser.y"
                                       {
        (yyval.param_list) = (yyvsp[-2].param_list);
        (yyval.param_list)->push_back((yyvsp[0].param));
    }
#line 1475 "parser.tab.cpp"
    break;

  case 18: /* param_list: param  */
#line 181 "parser.y"
            {
        (yyval.param_list) = new std::vector<ParamNode*>();
        (yyval.param_list)->push_back((yyvsp[0].param));
    }
#line 1484 "parser.tab.cpp"
    break;

  case 19: /* param: IDENTIFIER COLON_DELIMITER type  */
#line 188 "parser.y"
                                      {
        (yyval.param) = new ParamNode();
        (yyval.param)->name = (yyvsp[-2].text);
        (yyval.param)->type = (yyvsp[0].type);
    }
#line 1494 "parser.tab.cpp"
    break;

  case 20: /* declaration: variable_dec  */
#line 196 "parser.y"
                   {
        (yyval.decl) = (yyvsp[0].variable_dec);
    }
#line 1502 "parser.tab.cpp"
    break;

  case 21: /* declaration: function_dec  */
#line 199 "parser.y"
                   {
        (yyval.decl) = (yyvsp[0].function_dec);
    }
#line 1510 "parser.tab.cpp"
    break;

  case 22: /* variable_dec: VAR_KEYWORD IDENTIFIER COLON_DELIMITER type ASSIGN_OP expr SEMI_DELIMITER  */
#line 205 "parser.y"
                                                                                {
        (yyval.variable_dec) = new VarDecNode();
        (yyval.variable_dec)->name = (yyvsp[-5].text);
        (yyval.variable_dec)->type = (yyvsp[-3].type);
        (yyval.variable_dec)->expr = (yyvsp[-1].expr);
    }
#line 1521 "parser.tab.cpp"
    break;

  case 23: /* variable_dec: LET_KEYWORD IDENTIFIER COLON_DELIMITER type ASSIGN_OP expr SEMI_DELIMITER  */
#line 211 "parser.y"
                                                                                {
        (yyval.variable_dec) = new LetDecNode();
        (yyval.variable_dec)->name = (yyvsp[-5].text);
        (yyval.variable_dec)->type = (yyvsp[-3].type);
        (yyval.variable_dec)->expr = (yyvsp[-1].expr);
    }
#line 1532 "parser.tab.cpp"
    break;

  case 24: /* expr: literal  */
#line 219 "parser.y"
              {
        (yyval.expr) = (yyvsp[0].literal_expr);
    }
#line 1540 "parser.tab.cpp"
    break;

  case 25: /* expr: binary_expr  */
#line 222 "parser.y"
                  {
        (yyval.expr) = (yyvsp[0].binary_expr);
    }
#line 1548 "parser.tab.cpp"
    break;

  case 26: /* expr: unary_expr  */
#line 225 "parser.y"
                 {
        (yyval.expr) = (yyvsp[0].unary_expr);
    }
#line 1556 "parser.tab.cpp"
    break;

  case 27: /* expr: identifier_expr  */
#line 228 "parser.y"
                      {
        (yyval.expr) = (yyvsp[0].identifier_expr);
    }
#line 1564 "parser.tab.cpp"
    break;

  case 28: /* expr: function_call_expr  */
#line 231 "parser.y"
                         {
        (yyval.expr) = (yyvsp[0].function_call_expr);
    }
#line 1572 "parser.tab.cpp"
    break;

  case 29: /* literal: FLOAT_LITERAL  */
#line 236 "parser.y"
                    {
        (yyval.literal_expr) = new LiteralExprNode();
        (yyval.literal_expr)->value.f = (yyvsp[0].floatval);
        (yyval.literal_expr)->type = DataType::FLOAT;
    }
#line 1582 "parser.tab.cpp"
    break;

  case 30: /* literal: INTEGER_LITERAL  */
#line 241 "parser.y"
                      {
        (yyval.literal_expr) = new LiteralExprNode();
        (yyval.literal_expr)->value.i = (yyvsp[0].intval);
        (yyval.literal_expr)->type = DataType::INT;
    }
#line 1592 "parser.tab.cpp"
    break;

  case 31: /* literal: BOOL_LITERAL  */
#line 246 "parser.y"
                   {
        (yyval.literal_expr) = new LiteralExprNode();
        (yyval.literal_expr)->value.b = (yyvsp[0].boolval);
        (yyval.literal_expr)->type = DataType::BOOL;
    }
#line 1602 "parser.tab.cpp"
    break;

  case 32: /* binary_expr: expr PLUS_OP expr  */
#line 253 "parser.y"
                        {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("+");
    }
#line 1613 "parser.tab.cpp"
    break;

  case 33: /* binary_expr: expr MINUS_OP expr  */
#line 259 "parser.y"
                         {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("-");
    }
#line 1624 "parser.tab.cpp"
    break;

  case 34: /* binary_expr: expr MULTIPLY_OP expr  */
#line 265 "parser.y"
                            {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("*");
    }
#line 1635 "parser.tab.cpp"
    break;

  case 35: /* binary_expr: expr DIVIDE_OP expr  */
#line 271 "parser.y"
                          {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("/");
    }
#line 1646 "parser.tab.cpp"
    break;

  case 36: /* binary_expr: expr LT_OP expr  */
#line 277 "parser.y"
                      {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("<");
    }
#line 1657 "parser.tab.cpp"
    break;

  case 37: /* binary_expr: expr GT_OP expr  */
#line 283 "parser.y"
                      {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string(">");
    }
#line 1668 "parser.tab.cpp"
    break;

  case 38: /* binary_expr: expr LEQ_OP expr  */
#line 289 "parser.y"
                       {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("<=");
    }
#line 1679 "parser.tab.cpp"
    break;

  case 39: /* binary_expr: expr GEQ_OP expr  */
#line 295 "parser.y"
                       {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string(">=");
    }
#line 1690 "parser.tab.cpp"
    break;

  case 40: /* binary_expr: expr EQUAL_OP expr  */
#line 301 "parser.y"
                         {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("==");
    }
#line 1701 "parser.tab.cpp"
    break;

  case 41: /* binary_expr: expr NEQ_OP expr  */
#line 307 "parser.y"
                       {
        (yyval.binary_expr) = new BinaryExprNode();
        (yyval.binary_expr)->left = (yyvsp[-2].expr);
        (yyval.binary_expr)->right = (yyvsp[0].expr);
        (yyval.binary_expr)->op = new std::string("!=");
    }
#line 1712 "parser.tab.cpp"
    break;

  case 42: /* unary_expr: MINUS_OP expr  */
#line 315 "parser.y"
                                 {
        (yyval.unary_expr) = new UnaryExprNode();
        (yyval.unary_expr)->expr = (yyvsp[0].expr);
        (yyval.unary_expr)->op = new std::string("-");
    }
#line 1722 "parser.tab.cpp"
    break;

  case 43: /* identifier_expr: IDENTIFIER  */
#line 323 "parser.y"
                 {
        (yyval.identifier_expr) = new IdentifierExprNode();
        (yyval.identifier_expr)->name = (yyvsp[0].text);
    }
#line 1731 "parser.tab.cpp"
    break;

  case 44: /* function_call_expr: IDENTIFIER LPAREN_DELIMITER expr_list RPAREN_DELIMITER  */
#line 329 "parser.y"
                                                             {
        (yyval.function_call_expr) = new FunctionCallExprNode();
        (yyval.function_call_expr)->name = (yyvsp[-3].text);
        (yyval.function_call_expr)->args = (yyvsp[-1].expr_list);
    }
#line 1741 "parser.tab.cpp"
    break;

  case 45: /* expr_list: expr_list COMMA_DELIMITER expr  */
#line 337 "parser.y"
                                     {
        (yyval.expr_list) = (yyvsp[-2].expr_list);
        (yyval.expr_list)->push_back((yyvsp[0].expr));
    }
#line 1750 "parser.tab.cpp"
    break;

  case 46: /* expr_list: expr  */
#line 341 "parser.y"
           {
        (yyval.expr_list) = new std::vector<ExprNode*>();
        (yyval.expr_list)->push_back((yyvsp[0].expr));
    }
#line 1759 "parser.tab.cpp"
    break;

  case 47: /* expr_list: %empty  */
#line 345 "parser.y"
             {
        (yyval.expr_list) = new std::vector<ExprNode*>();
    }
#line 1767 "parser.tab.cpp"
    break;

  case 48: /* statement: print_stmt  */
#line 351 "parser.y"
                 {
        (yyval.statement) = (yyvsp[0].print_stmt);
    }
#line 1775 "parser.tab.cpp"
    break;

  case 49: /* statement: assignment_stmt  */
#line 354 "parser.y"
                      {
        (yyval.statement) = (yyvsp[0].assignment_stmt);
    }
#line 1783 "parser.tab.cpp"
    break;

  case 50: /* statement: if_stmt  */
#line 357 "parser.y"
              {
        (yyval.statement) = (yyvsp[0].if_stmt);
    }
#line 1791 "parser.tab.cpp"
    break;

  case 51: /* statement: while_stmt  */
#line 360 "parser.y"
                 {
        (yyval.statement) = (yyvsp[0].while_stmt);
    }
#line 1799 "parser.tab.cpp"
    break;

  case 52: /* statement: return_stmt  */
#line 363 "parser.y"
                  {
        (yyval.statement) = (yyvsp[0].return_stmt);
    }
#line 1807 "parser.tab.cpp"
    break;

  case 53: /* print_stmt: PRINT_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER SEMI_DELIMITER  */
#line 368 "parser.y"
                                                                          {
        (yyval.print_stmt) = new PrintStmtNode();
        (yyval.print_stmt)->expr = (yyvsp[-2].expr);
    }
#line 1816 "parser.tab.cpp"
    break;

  case 54: /* assignment_stmt: IDENTIFIER ASSIGN_OP expr SEMI_DELIMITER  */
#line 374 "parser.y"
                                               {
        (yyval.assignment_stmt) = new AssignmentStmtNode();
        (yyval.assignment_stmt)->name = (yyvsp[-3].text);
        (yyval.assignment_stmt)->expr = (yyvsp[-1].expr);
    }
#line 1826 "parser.tab.cpp"
    break;

  case 55: /* if_stmt: IF_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER block  */
#line 381 "parser.y"
                                                              {
        (yyval.if_stmt) = new IfStmtNode();
        (yyval.if_stmt)->condition = (yyvsp[-2].expr);
        (yyval.if_stmt)->then_block = (yyvsp[0].code_item_list);
        (yyval.if_stmt)->else_block = nullptr;
    }
#line 1837 "parser.tab.cpp"
    break;

  case 56: /* if_stmt: IF_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER block ELSE_KEYWORD block  */
#line 387 "parser.y"
                                                                                 {
        (yyval.if_stmt) = new IfStmtNode();
        (yyval.if_stmt)->condition = (yyvsp[-4].expr);
        (yyval.if_stmt)->then_block = (yyvsp[-2].code_item_list);
        (yyval.if_stmt)->else_block = (yyvsp[0].code_item_list);
    }
#line 1848 "parser.tab.cpp"
    break;

  case 57: /* while_stmt: WHILE_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER block  */
#line 395 "parser.y"
                                                                 {
        (yyval.while_stmt) = new WhileStmtNode();
        (yyval.while_stmt)->condition = (yyvsp[-2].expr);
        (yyval.while_stmt)->block = (yyvsp[0].code_item_list);
    }
#line 1858 "parser.tab.cpp"
    break;

  case 58: /* return_stmt: RETURN_KEYWORD expr SEMI_DELIMITER  */
#line 402 "parser.y"
                                         {
        (yyval.return_stmt) = new ReturnStmtNode();
        (yyval.return_stmt)->expr = (yyvsp[-1].expr);
    }
#line 1867 "parser.tab.cpp"
    break;


#line 1871 "parser.tab.cpp"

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
  *++yylsp = yyloc;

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
      yyerror (root, YY_("syntax error"));
    }

  yyerror_range[1] = yylloc;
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
                      yytoken, &yylval, &yylloc, root);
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

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp, root);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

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
  yyerror (root, YY_("memory exhausted"));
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
                  yytoken, &yylval, &yylloc, root);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp, root);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 407 "parser.y"


void yyerror(ASTNode** root, const char* s) {
    (void)root;
    (void)s;
    throw ParserException(yylloc.first_line, yylloc.first_column);
}
