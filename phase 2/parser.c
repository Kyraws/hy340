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
#include "symbol.h"


extern int yylex();
extern SymTableEntry * SymError;
extern char * yytext;
extern int yylineno;
extern FILE * yyin;
extern FILE* file;
extern void purple();
extern void red();
extern void reset();
extern int is_library(const char * name);
void yyerror(const char *yaccerror);
void print(int scope, int line);
char * generate_unnamed_func();
// extern SymTableEntry ;

int max_scope=0;
int scope = 0;
int func_scope = 0;
int loop_scope=0;
int unnamedFunc=0;


#line 100 "parser.c"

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

#include "parser.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IF = 3,                         /* IF  */
  YYSYMBOL_ELSE = 4,                       /* ELSE  */
  YYSYMBOL_WHILE = 5,                      /* WHILE  */
  YYSYMBOL_FOR = 6,                        /* FOR  */
  YYSYMBOL_FUNCTION = 7,                   /* FUNCTION  */
  YYSYMBOL_RETURN = 8,                     /* RETURN  */
  YYSYMBOL_BREAK = 9,                      /* BREAK  */
  YYSYMBOL_CONTINUE = 10,                  /* CONTINUE  */
  YYSYMBOL_AND = 11,                       /* AND  */
  YYSYMBOL_NOT = 12,                       /* NOT  */
  YYSYMBOL_OR = 13,                        /* OR  */
  YYSYMBOL_LOCAL = 14,                     /* LOCAL  */
  YYSYMBOL_TRUE = 15,                      /* TRUE  */
  YYSYMBOL_FALSE = 16,                     /* FALSE  */
  YYSYMBOL_NIL = 17,                       /* NIL  */
  YYSYMBOL_ASSIGN = 18,                    /* ASSIGN  */
  YYSYMBOL_PLUS = 19,                      /* PLUS  */
  YYSYMBOL_MINUS = 20,                     /* MINUS  */
  YYSYMBOL_MULTIPLY = 21,                  /* MULTIPLY  */
  YYSYMBOL_DIVIDE = 22,                    /* DIVIDE  */
  YYSYMBOL_MODULO = 23,                    /* MODULO  */
  YYSYMBOL_EQUALS = 24,                    /* EQUALS  */
  YYSYMBOL_NOT_EQUALS = 25,                /* NOT_EQUALS  */
  YYSYMBOL_PLUS_PLUS = 26,                 /* PLUS_PLUS  */
  YYSYMBOL_MINUS_MINUS = 27,               /* MINUS_MINUS  */
  YYSYMBOL_GREATER_THAN = 28,              /* GREATER_THAN  */
  YYSYMBOL_GREATER_EQUAL = 29,             /* GREATER_EQUAL  */
  YYSYMBOL_LESS_THAN = 30,                 /* LESS_THAN  */
  YYSYMBOL_LESS_EQUAL = 31,                /* LESS_EQUAL  */
  YYSYMBOL_INTEGER = 32,                   /* INTEGER  */
  YYSYMBOL_REAL = 33,                      /* REAL  */
  YYSYMBOL_ID = 34,                        /* ID  */
  YYSYMBOL_STRING = 35,                    /* STRING  */
  YYSYMBOL_SPACE = 36,                     /* SPACE  */
  YYSYMBOL_NEWLINE = 37,                   /* NEWLINE  */
  YYSYMBOL_LEFT_BRACE = 38,                /* LEFT_BRACE  */
  YYSYMBOL_RIGHT_BRACE = 39,               /* RIGHT_BRACE  */
  YYSYMBOL_LEFT_BRACKET = 40,              /* LEFT_BRACKET  */
  YYSYMBOL_RIGHT_BRACKET = 41,             /* RIGHT_BRACKET  */
  YYSYMBOL_LEFT_PARENTHESIS = 42,          /* LEFT_PARENTHESIS  */
  YYSYMBOL_RIGHT_PARENTHESIS = 43,         /* RIGHT_PARENTHESIS  */
  YYSYMBOL_SEMICOLON = 44,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 45,                     /* COMMA  */
  YYSYMBOL_FULLSTOP = 46,                  /* FULLSTOP  */
  YYSYMBOL_COLON = 47,                     /* COLON  */
  YYSYMBOL_DOUBLE_FULLSTOP = 48,           /* DOUBLE_FULLSTOP  */
  YYSYMBOL_DOUBLE_COLON = 49,              /* DOUBLE_COLON  */
  YYSYMBOL_UMINUS = 50,                    /* UMINUS  */
  YYSYMBOL_BLOCK_COMMENT = 51,             /* BLOCK_COMMENT  */
  YYSYMBOL_LINE_COMMENT = 52,              /* LINE_COMMENT  */
  YYSYMBOL_UNKNOWN = 53,                   /* UNKNOWN  */
  YYSYMBOL_YYACCEPT = 54,                  /* $accept  */
  YYSYMBOL_program = 55,                   /* program  */
  YYSYMBOL_stmt = 56,                      /* stmt  */
  YYSYMBOL_expr = 57,                      /* expr  */
  YYSYMBOL_term = 58,                      /* term  */
  YYSYMBOL_assignexpr = 59,                /* assignexpr  */
  YYSYMBOL_primary = 60,                   /* primary  */
  YYSYMBOL_lvalue = 61,                    /* lvalue  */
  YYSYMBOL_member = 62,                    /* member  */
  YYSYMBOL_call = 63,                      /* call  */
  YYSYMBOL_callsufix = 64,                 /* callsufix  */
  YYSYMBOL_normcall = 65,                  /* normcall  */
  YYSYMBOL_methodcall = 66,                /* methodcall  */
  YYSYMBOL_elist = 67,                     /* elist  */
  YYSYMBOL_elist_expressions = 68,         /* elist_expressions  */
  YYSYMBOL_objectdef = 69,                 /* objectdef  */
  YYSYMBOL_objectdef_expressions = 70,     /* objectdef_expressions  */
  YYSYMBOL_indexed = 71,                   /* indexed  */
  YYSYMBOL_indexedelem = 72,               /* indexedelem  */
  YYSYMBOL_block = 73,                     /* block  */
  YYSYMBOL_74_1 = 74,                      /* $@1  */
  YYSYMBOL_block_expressions = 75,         /* block_expressions  */
  YYSYMBOL_funcdef = 76,                   /* funcdef  */
  YYSYMBOL_77_2 = 77,                      /* $@2  */
  YYSYMBOL_78_3 = 78,                      /* $@3  */
  YYSYMBOL_79_4 = 79,                      /* $@4  */
  YYSYMBOL_80_5 = 80,                      /* $@5  */
  YYSYMBOL_funcdef_expressions = 81,       /* funcdef_expressions  */
  YYSYMBOL_const = 82,                     /* const  */
  YYSYMBOL_number = 83,                    /* number  */
  YYSYMBOL_idlist = 84,                    /* idlist  */
  YYSYMBOL_85_6 = 85,                      /* $@6  */
  YYSYMBOL_86_7 = 86,                      /* $@7  */
  YYSYMBOL_ifstmt = 87,                    /* ifstmt  */
  YYSYMBOL_88_8 = 88,                      /* $@8  */
  YYSYMBOL_ifstmt_expressions = 89,        /* ifstmt_expressions  */
  YYSYMBOL_whilestmt = 90,                 /* whilestmt  */
  YYSYMBOL_91_9 = 91,                      /* $@9  */
  YYSYMBOL_forstmt = 92,                   /* forstmt  */
  YYSYMBOL_93_10 = 93,                     /* $@10  */
  YYSYMBOL_returnstmt = 94                 /* returnstmt  */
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
#define YYFINAL  69
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   594

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  54
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  41
/* YYNRULES -- Number of rules.  */
#define YYNRULES  101
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  185

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   308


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
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   134,   134,   135,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,   166,   170,
     171,   172,   173,   174,   175,   176,   177,   180,   183,   184,
     185,   186,   187,   190,   206,   222,   231,   234,   237,   238,
     241,   245,   246,   247,   250,   251,   254,   257,   261,   262,
     266,   267,   271,   274,   275,   280,   281,   282,   287,   290,
     290,   294,   295,   298,   299,   301,   306,   298,   313,   330,
     337,   338,   339,   340,   341,   344,   345,   348,   348,   359,
     359,   370,   374,   374,   377,   378,   381,   381,   385,   385,
     387,   388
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
  "\"end of file\"", "error", "\"invalid token\"", "IF", "ELSE", "WHILE",
  "FOR", "FUNCTION", "RETURN", "BREAK", "CONTINUE", "AND", "NOT", "OR",
  "LOCAL", "TRUE", "FALSE", "NIL", "ASSIGN", "PLUS", "MINUS", "MULTIPLY",
  "DIVIDE", "MODULO", "EQUALS", "NOT_EQUALS", "PLUS_PLUS", "MINUS_MINUS",
  "GREATER_THAN", "GREATER_EQUAL", "LESS_THAN", "LESS_EQUAL", "INTEGER",
  "REAL", "ID", "STRING", "SPACE", "NEWLINE", "LEFT_BRACE", "RIGHT_BRACE",
  "LEFT_BRACKET", "RIGHT_BRACKET", "LEFT_PARENTHESIS", "RIGHT_PARENTHESIS",
  "SEMICOLON", "COMMA", "FULLSTOP", "COLON", "DOUBLE_FULLSTOP",
  "DOUBLE_COLON", "UMINUS", "BLOCK_COMMENT", "LINE_COMMENT", "UNKNOWN",
  "$accept", "program", "stmt", "expr", "term", "assignexpr", "primary",
  "lvalue", "member", "call", "callsufix", "normcall", "methodcall",
  "elist", "elist_expressions", "objectdef", "objectdef_expressions",
  "indexed", "indexedelem", "block", "$@1", "block_expressions", "funcdef",
  "$@2", "$@3", "$@4", "$@5", "funcdef_expressions", "const", "number",
  "idlist", "$@6", "$@7", "ifstmt", "$@8", "ifstmt_expressions",
  "whilestmt", "$@9", "forstmt", "$@10", "returnstmt", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-168)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     144,   -30,   -24,   -22,  -168,   212,   -10,     2,   243,    -6,
    -168,  -168,  -168,    51,    51,  -168,  -168,  -168,  -168,  -168,
       9,   183,  -168,    -2,   243,    22,   144,   323,  -168,  -168,
    -168,    61,  -168,   -13,  -168,  -168,  -168,  -168,  -168,  -168,
    -168,  -168,  -168,   243,   243,   243,    26,  -168,   349,  -168,
    -168,  -168,  -168,    49,    15,   -13,    15,   144,   243,    24,
     296,  -168,    23,  -168,   -31,   401,    39,  -168,  -168,  -168,
    -168,   243,   243,   243,   243,   243,   243,   243,   243,   243,
     243,   243,   243,   243,  -168,   243,  -168,  -168,   243,   243,
      52,    55,  -168,  -168,  -168,   243,   243,    58,   426,   451,
      53,  -168,  -168,  -168,    56,   144,    57,   275,   -31,   243,
    -168,  -168,  -168,  -168,    64,   550,   537,   -12,   -12,  -168,
    -168,  -168,   563,   563,   309,   309,   309,   309,   522,   476,
      65,  -168,    68,   499,    70,  -168,   144,  -168,   243,    69,
      64,  -168,  -168,   243,  -168,   296,   243,  -168,  -168,   243,
    -168,  -168,  -168,   144,   375,  -168,   106,  -168,    71,    72,
     112,  -168,   243,   -28,  -168,  -168,  -168,   144,  -168,    77,
    -168,    87,    79,  -168,  -168,   -28,  -168,  -168,   144,  -168,
     -28,    86,  -168,  -168,  -168
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     0,     0,    73,     0,     0,     0,     0,     0,
      82,    83,    84,     0,     0,    85,    86,    43,    81,    69,
      59,     0,    13,     0,     0,     0,     3,     0,    28,    14,
      36,    38,    46,    39,    40,    11,    12,    42,    80,     5,
       6,     7,     8,     0,     0,    59,    79,   101,     0,     9,
      10,    31,    44,     0,    32,     0,    34,    72,     0,     0,
      61,    63,     0,    64,    67,     0,     0,    45,    30,     1,
       2,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     4,     0,    33,    35,     0,    59,
       0,     0,    52,    54,    55,     0,    59,     0,     0,     0,
       0,    78,    74,   100,     0,    72,     0,     0,    67,     0,
      58,    62,    65,    29,    41,    26,    27,    15,    16,    17,
      18,    19,    24,    25,    20,    21,    22,    23,    37,     0,
       0,    47,     0,     0,     0,    49,     0,    96,     0,     0,
       0,    71,    70,     0,    66,    61,    59,    48,    56,    59,
      50,    51,    92,     0,     0,    75,     0,    60,     0,     0,
      95,    97,    59,    91,    68,    53,    57,     0,    93,     0,
      87,     0,     0,    94,    98,    91,    89,    76,     0,    88,
      91,     0,    99,    90,    77
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -168,   113,   -55,    -5,  -168,  -168,  -168,    17,  -168,    81,
    -168,  -168,  -168,   -44,    -3,  -168,  -168,   -60,    73,   -41,
    -168,    38,   -16,  -168,  -168,  -168,  -168,  -168,  -168,  -168,
    -167,  -168,  -168,  -168,  -168,  -168,  -168,  -168,  -168,  -168,
    -168
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      92,    93,    94,    61,   110,    34,    62,    63,    64,    35,
      57,   106,    36,    46,   139,   163,   181,   102,    37,    38,
     172,   175,   180,    39,   160,   168,    40,   153,    41,   178,
      42
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      48,   100,   105,    51,   112,    66,   170,    58,   179,    75,
      76,    77,    43,   183,    59,    60,    65,   171,    44,    68,
      45,     8,    69,     9,    10,    11,    12,    95,    52,    96,
      54,    56,    67,    97,    49,    13,    14,   104,    98,    99,
      60,    15,    16,    17,    18,   130,    50,    58,   144,    20,
     105,    21,   134,   107,    59,    88,     4,    89,    23,    24,
     101,    90,    58,    91,   111,     9,   115,   116,   117,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,    85,
     128,   152,   114,   129,    60,    17,   131,    86,    87,   132,
     133,    60,   135,    53,    55,    55,   142,   138,   161,   140,
      23,    88,   158,    89,   145,   159,   146,    90,   148,    91,
     149,   155,   173,   151,   165,   166,   167,    71,   169,    72,
     174,   176,   177,   182,    19,    73,    74,    75,    76,    77,
      78,    79,   108,   154,    80,    81,    82,    83,   156,    70,
     184,    60,   157,   141,    60,   164,     0,     1,     0,     2,
       3,     4,     5,     6,     7,     0,     8,    60,     9,    10,
      11,    12,     0,     0,     0,     0,     0,     0,     0,     0,
      13,    14,     0,     0,     0,     0,    15,    16,    17,    18,
       0,     0,    19,     0,    20,     0,    21,     0,    22,     0,
       4,     0,     0,    23,    24,     8,     0,     9,    10,    11,
      12,     0,     0,     0,     0,     0,     0,     0,     0,    13,
      14,     0,     0,     0,     0,    15,    16,    17,    18,     0,
       0,     0,     0,    20,     8,    21,     9,    10,    11,    12,
       0,     0,    23,    24,     0,     0,     0,     0,    13,    14,
       0,     0,     0,     0,    15,    16,    17,    18,     0,     0,
       0,     0,    20,     0,    21,     8,    47,     9,    10,    11,
      12,    23,    24,     0,     0,     0,     0,     0,     0,    13,
      14,     0,     0,     0,     0,    15,    16,    17,    18,     0,
       0,     0,     0,    20,     0,    21,    71,     0,    72,     0,
       0,     0,    23,    24,    73,    74,    75,    76,    77,    78,
      79,     0,     0,    80,    81,    82,    83,    71,     0,    72,
       0,     0,     0,     0,     0,    73,    74,    75,    76,    77,
      78,    79,   143,     0,    80,    81,    82,    83,    73,    74,
      75,    76,    77,     0,    71,     0,    72,    -1,    -1,    -1,
      -1,   109,    73,    74,    75,    76,    77,    78,    79,     0,
       0,    80,    81,    82,    83,     0,     0,     0,     0,     0,
      71,     0,    72,     0,     0,     0,     0,    84,    73,    74,
      75,    76,    77,    78,    79,     0,     0,    80,    81,    82,
      83,     0,     0,     0,     0,     0,    71,     0,    72,     0,
       0,     0,     0,   103,    73,    74,    75,    76,    77,    78,
      79,     0,     0,    80,    81,    82,    83,     0,     0,     0,
       0,     0,    71,     0,    72,     0,     0,     0,     0,   162,
      73,    74,    75,    76,    77,    78,    79,     0,     0,    80,
      81,    82,    83,     0,     0,     0,     0,    71,     0,    72,
       0,     0,     0,     0,   113,    73,    74,    75,    76,    77,
      78,    79,     0,     0,    80,    81,    82,    83,     0,     0,
       0,     0,    71,     0,    72,     0,     0,     0,     0,   136,
      73,    74,    75,    76,    77,    78,    79,     0,     0,    80,
      81,    82,    83,     0,     0,     0,     0,    71,     0,    72,
       0,     0,     0,     0,   137,    73,    74,    75,    76,    77,
      78,    79,     0,     0,    80,    81,    82,    83,     0,     0,
      71,     0,    72,     0,     0,     0,     0,   147,    73,    74,
      75,    76,    77,    78,    79,     0,     0,    80,    81,    82,
      83,     0,     0,    71,     0,    72,     0,     0,     0,     0,
     150,    73,    74,    75,    76,    77,    78,    79,    71,     0,
      80,    81,    82,    83,     0,     0,    73,    74,    75,    76,
      77,    78,    79,     0,     0,    80,    81,    82,    83,    73,
      74,    75,    76,    77,    78,    79,     0,     0,    80,    81,
      82,    83,    73,    74,    75,    76,    77,    -1,    -1,     0,
       0,    80,    81,    82,    83
};

static const yytype_int16 yycheck[] =
{
       5,    45,    57,     8,    64,    21,    34,    38,   175,    21,
      22,    23,    42,   180,    45,    20,    21,    45,    42,    24,
      42,    12,     0,    14,    15,    16,    17,    40,    34,    42,
      13,    14,    34,    46,    44,    26,    27,    53,    43,    44,
      45,    32,    33,    34,    35,    89,    44,    38,   108,    40,
     105,    42,    96,    58,    45,    40,     7,    42,    49,    50,
      34,    46,    38,    48,    41,    14,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    18,
      85,   136,    43,    88,    89,    34,    34,    26,    27,    34,
      95,    96,    34,    42,    13,    14,    39,    44,   153,    43,
      49,    40,   146,    42,   109,   149,    42,    46,    43,    48,
      42,    42,   167,    43,    43,    43,     4,    11,   162,    13,
      43,    34,    43,   178,    38,    19,    20,    21,    22,    23,
      24,    25,    59,   138,    28,    29,    30,    31,   143,    26,
     181,   146,   145,   105,   149,    39,    -1,     3,    -1,     5,
       6,     7,     8,     9,    10,    -1,    12,   162,    14,    15,
      16,    17,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      26,    27,    -1,    -1,    -1,    -1,    32,    33,    34,    35,
      -1,    -1,    38,    -1,    40,    -1,    42,    -1,    44,    -1,
       7,    -1,    -1,    49,    50,    12,    -1,    14,    15,    16,
      17,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    26,
      27,    -1,    -1,    -1,    -1,    32,    33,    34,    35,    -1,
      -1,    -1,    -1,    40,    12,    42,    14,    15,    16,    17,
      -1,    -1,    49,    50,    -1,    -1,    -1,    -1,    26,    27,
      -1,    -1,    -1,    -1,    32,    33,    34,    35,    -1,    -1,
      -1,    -1,    40,    -1,    42,    12,    44,    14,    15,    16,
      17,    49,    50,    -1,    -1,    -1,    -1,    -1,    -1,    26,
      27,    -1,    -1,    -1,    -1,    32,    33,    34,    35,    -1,
      -1,    -1,    -1,    40,    -1,    42,    11,    -1,    13,    -1,
      -1,    -1,    49,    50,    19,    20,    21,    22,    23,    24,
      25,    -1,    -1,    28,    29,    30,    31,    11,    -1,    13,
      -1,    -1,    -1,    -1,    -1,    19,    20,    21,    22,    23,
      24,    25,    47,    -1,    28,    29,    30,    31,    19,    20,
      21,    22,    23,    -1,    11,    -1,    13,    28,    29,    30,
      31,    45,    19,    20,    21,    22,    23,    24,    25,    -1,
      -1,    28,    29,    30,    31,    -1,    -1,    -1,    -1,    -1,
      11,    -1,    13,    -1,    -1,    -1,    -1,    44,    19,    20,
      21,    22,    23,    24,    25,    -1,    -1,    28,    29,    30,
      31,    -1,    -1,    -1,    -1,    -1,    11,    -1,    13,    -1,
      -1,    -1,    -1,    44,    19,    20,    21,    22,    23,    24,
      25,    -1,    -1,    28,    29,    30,    31,    -1,    -1,    -1,
      -1,    -1,    11,    -1,    13,    -1,    -1,    -1,    -1,    44,
      19,    20,    21,    22,    23,    24,    25,    -1,    -1,    28,
      29,    30,    31,    -1,    -1,    -1,    -1,    11,    -1,    13,
      -1,    -1,    -1,    -1,    43,    19,    20,    21,    22,    23,
      24,    25,    -1,    -1,    28,    29,    30,    31,    -1,    -1,
      -1,    -1,    11,    -1,    13,    -1,    -1,    -1,    -1,    43,
      19,    20,    21,    22,    23,    24,    25,    -1,    -1,    28,
      29,    30,    31,    -1,    -1,    -1,    -1,    11,    -1,    13,
      -1,    -1,    -1,    -1,    43,    19,    20,    21,    22,    23,
      24,    25,    -1,    -1,    28,    29,    30,    31,    -1,    -1,
      11,    -1,    13,    -1,    -1,    -1,    -1,    41,    19,    20,
      21,    22,    23,    24,    25,    -1,    -1,    28,    29,    30,
      31,    -1,    -1,    11,    -1,    13,    -1,    -1,    -1,    -1,
      41,    19,    20,    21,    22,    23,    24,    25,    11,    -1,
      28,    29,    30,    31,    -1,    -1,    19,    20,    21,    22,
      23,    24,    25,    -1,    -1,    28,    29,    30,    31,    19,
      20,    21,    22,    23,    24,    25,    -1,    -1,    28,    29,
      30,    31,    19,    20,    21,    22,    23,    24,    25,    -1,
      -1,    28,    29,    30,    31
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     5,     6,     7,     8,     9,    10,    12,    14,
      15,    16,    17,    26,    27,    32,    33,    34,    35,    38,
      40,    42,    44,    49,    50,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    69,    73,    76,    82,    83,    87,
      90,    92,    94,    42,    42,    42,    77,    44,    57,    44,
      44,    57,    34,    42,    61,    63,    61,    74,    38,    45,
      57,    67,    70,    71,    72,    57,    76,    34,    57,     0,
      55,    11,    13,    19,    20,    21,    22,    23,    24,    25,
      28,    29,    30,    31,    44,    18,    26,    27,    40,    42,
      46,    48,    64,    65,    66,    40,    42,    46,    57,    57,
      67,    34,    81,    44,    76,    56,    75,    57,    72,    45,
      68,    41,    71,    43,    43,    57,    57,    57,    57,    57,
      57,    57,    57,    57,    57,    57,    57,    57,    57,    57,
      67,    34,    34,    57,    67,    34,    43,    43,    44,    78,
      43,    75,    39,    47,    71,    57,    42,    41,    43,    42,
      41,    43,    56,    91,    57,    42,    57,    68,    67,    67,
      88,    56,    44,    79,    39,    43,    43,     4,    89,    67,
      34,    45,    84,    56,    43,    85,    34,    43,    93,    84,
      86,    80,    56,    84,    73
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    54,    55,    55,    56,    56,    56,    56,    56,    56,
      56,    56,    56,    56,    57,    57,    57,    57,    57,    57,
      57,    57,    57,    57,    57,    57,    57,    57,    57,    58,
      58,    58,    58,    58,    58,    58,    58,    59,    60,    60,
      60,    60,    60,    61,    61,    61,    61,    62,    62,    62,
      62,    63,    63,    63,    64,    64,    65,    66,    67,    67,
      68,    68,    69,    70,    70,    71,    71,    71,    72,    74,
      73,    75,    75,    77,    78,    79,    80,    76,    81,    81,
      82,    82,    82,    82,    82,    83,    83,    85,    84,    86,
      84,    84,    88,    87,    89,    89,    91,    90,    93,    92,
      94,    94
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     2,     0,     2,     1,     1,     1,     1,     2,
       2,     1,     1,     1,     1,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     1,     3,
       2,     2,     2,     2,     2,     2,     1,     3,     1,     1,
       1,     3,     1,     1,     2,     2,     1,     3,     4,     3,
       4,     4,     2,     6,     1,     1,     3,     5,     2,     0,
       3,     0,     3,     1,     1,     2,     3,     0,     5,     0,
       4,     2,     0,     0,     0,     0,     0,    10,     1,     0,
       1,     1,     1,     1,     1,     1,     1,     0,     3,     0,
       4,     0,     0,     7,     2,     0,     0,     6,     0,    10,
       3,     2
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
  case 3: /* program: %empty  */
#line 135 "parser.y"
                                 {}
#line 1396 "parser.c"
    break;

  case 4: /* stmt: expr SEMICOLON  */
#line 139 "parser.y"
                                                                {  }
#line 1402 "parser.c"
    break;

  case 5: /* stmt: ifstmt  */
#line 140 "parser.y"
                                                                                {  }
#line 1408 "parser.c"
    break;

  case 6: /* stmt: whilestmt  */
#line 141 "parser.y"
                                                                                {  }
#line 1414 "parser.c"
    break;

  case 7: /* stmt: forstmt  */
#line 142 "parser.y"
                                                                                {  }
#line 1420 "parser.c"
    break;

  case 8: /* stmt: returnstmt  */
#line 143 "parser.y"
                                                                                {  }
#line 1426 "parser.c"
    break;

  case 9: /* stmt: BREAK SEMICOLON  */
#line 144 "parser.y"
                                                            {if(loop_scope <1) yyerror("You cannot BREAK while not in a loop") ; }
#line 1432 "parser.c"
    break;

  case 10: /* stmt: CONTINUE SEMICOLON  */
#line 145 "parser.y"
                                            {if(loop_scope <1) yyerror("You cannot CONTINUE while not in a loop") ;  }
#line 1438 "parser.c"
    break;

  case 11: /* stmt: block  */
#line 146 "parser.y"
                                                                                { }
#line 1444 "parser.c"
    break;

  case 12: /* stmt: funcdef  */
#line 147 "parser.y"
                                                                                {  }
#line 1450 "parser.c"
    break;

  case 13: /* stmt: SEMICOLON  */
#line 148 "parser.y"
                                                                                {  }
#line 1456 "parser.c"
    break;

  case 14: /* expr: assignexpr  */
#line 152 "parser.y"
                                                                        {  }
#line 1462 "parser.c"
    break;

  case 15: /* expr: expr PLUS expr  */
#line 153 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) + (yyvsp[0].intVal);		printf("expr + expr %d + %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1468 "parser.c"
    break;

  case 16: /* expr: expr MINUS expr  */
#line 154 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) - (yyvsp[0].intVal);		printf("expr - expr %d - %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1474 "parser.c"
    break;

  case 17: /* expr: expr MULTIPLY expr  */
#line 155 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) * (yyvsp[0].intVal);		printf("expr * expr %d * %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1480 "parser.c"
    break;

  case 18: /* expr: expr DIVIDE expr  */
#line 156 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) / (yyvsp[0].intVal);		printf("expr / expr %d / %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1486 "parser.c"
    break;

  case 19: /* expr: expr MODULO expr  */
#line 157 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) % (yyvsp[0].intVal);		printf("expr mod expr %d %% %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1492 "parser.c"
    break;

  case 20: /* expr: expr GREATER_THAN expr  */
#line 158 "parser.y"
                                                                { (yyval.intVal) = (yyvsp[-2].intVal) > (yyvsp[0].intVal);		printf("expr > expr %d > %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1498 "parser.c"
    break;

  case 21: /* expr: expr GREATER_EQUAL expr  */
#line 159 "parser.y"
                                                                { (yyval.intVal) = (yyvsp[-2].intVal) >= (yyvsp[0].intVal);	printf("expr >= expr %d >= %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1504 "parser.c"
    break;

  case 22: /* expr: expr LESS_THAN expr  */
#line 160 "parser.y"
                                                                { (yyval.intVal) = (yyvsp[-2].intVal) < (yyvsp[0].intVal);		printf("expr < expr %d < %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1510 "parser.c"
    break;

  case 23: /* expr: expr LESS_EQUAL expr  */
#line 161 "parser.y"
                                                                { (yyval.intVal) = (yyvsp[-2].intVal) <= (yyvsp[0].intVal);	printf("expr: expr <= expr %d <= %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1516 "parser.c"
    break;

  case 24: /* expr: expr EQUALS expr  */
#line 162 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) == (yyvsp[0].intVal);	printf("expr: expr == expr %d == %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1522 "parser.c"
    break;

  case 25: /* expr: expr NOT_EQUALS expr  */
#line 163 "parser.y"
                                                                { (yyval.intVal) = (yyvsp[-2].intVal) != (yyvsp[0].intVal);	printf("expr: expr != expr %d != %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1528 "parser.c"
    break;

  case 26: /* expr: expr AND expr  */
#line 164 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) && (yyvsp[0].intVal);	printf("expr: expr && expr %d && %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1534 "parser.c"
    break;

  case 27: /* expr: expr OR expr  */
#line 165 "parser.y"
                                                                        { (yyval.intVal) = (yyvsp[-2].intVal) || (yyvsp[0].intVal);	printf("expr: expr || expr %d || %d = %d\n", (yyvsp[-2].intVal), (yyvsp[0].intVal),(yyval.intVal)); }
#line 1540 "parser.c"
    break;

  case 29: /* term: LEFT_PARENTHESIS expr RIGHT_PARENTHESIS  */
#line 170 "parser.y"
                                                                                { }
#line 1546 "parser.c"
    break;

  case 30: /* term: UMINUS expr  */
#line 171 "parser.y"
                                                                                                                {  }
#line 1552 "parser.c"
    break;

  case 31: /* term: NOT expr  */
#line 172 "parser.y"
                                                                                                                        {  }
#line 1558 "parser.c"
    break;

  case 32: /* term: PLUS_PLUS lvalue  */
#line 173 "parser.y"
                                                                                                                {if((yyvsp[0].symVal) != NULL){if( ((yyvsp[0].symVal)->type == LIBFUNC) || ((yyvsp[0].symVal)->type == USERFUNC) ) yyerror("Cannot use function as lvalue (++lvalue)");}}
#line 1564 "parser.c"
    break;

  case 33: /* term: lvalue PLUS_PLUS  */
#line 174 "parser.y"
                                                                                                                {if((yyvsp[-1].symVal) != NULL){if( ((yyvsp[-1].symVal)->type == LIBFUNC) || ((yyvsp[-1].symVal)->type == USERFUNC) ) yyerror("Cannot use function as lvalue (lvalue++)");}}
#line 1570 "parser.c"
    break;

  case 34: /* term: MINUS_MINUS lvalue  */
#line 175 "parser.y"
                                                                                                                {if((yyvsp[0].symVal) != NULL){if( ((yyvsp[0].symVal)->type == LIBFUNC) || ((yyvsp[0].symVal)->type == USERFUNC) ) yyerror("Cannot use function as lvalue (--lvalue)");} }
#line 1576 "parser.c"
    break;

  case 35: /* term: lvalue MINUS_MINUS  */
#line 176 "parser.y"
                                                                                                                {if((yyvsp[-1].symVal) != NULL){if( ((yyvsp[-1].symVal)->type == LIBFUNC) || ((yyvsp[-1].symVal)->type == USERFUNC) ) yyerror("Cannot use function as lvalue (lvalue--)");}}
#line 1582 "parser.c"
    break;

  case 36: /* term: primary  */
#line 177 "parser.y"
                                                                                                                        {  }
#line 1588 "parser.c"
    break;

  case 37: /* assignexpr: lvalue ASSIGN expr  */
#line 180 "parser.y"
                                                                {if((yyvsp[-2].symVal) != NULL){if( ((yyvsp[-2].symVal)->type == LIBFUNC) || ((yyvsp[-2].symVal)->type == USERFUNC) ) yyerror("Cannot assign to a function \"=\" ");} }
#line 1594 "parser.c"
    break;

  case 38: /* primary: lvalue  */
#line 183 "parser.y"
                                                                {  }
#line 1600 "parser.c"
    break;

  case 39: /* primary: call  */
#line 184 "parser.y"
                                                                        {  }
#line 1606 "parser.c"
    break;

  case 40: /* primary: objectdef  */
#line 185 "parser.y"
                                                                        {  }
#line 1612 "parser.c"
    break;

  case 41: /* primary: LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS  */
#line 186 "parser.y"
                                                                                        { }
#line 1618 "parser.c"
    break;

  case 42: /* primary: const  */
#line 187 "parser.y"
                                                                        { }
#line 1624 "parser.c"
    break;

  case 43: /* lvalue: ID  */
#line 190 "parser.y"
                                                        { 
									
									(yyval.symVal) = SymTable_lookup_all((yyvsp[0].stringVal),func_scope,scope);
										if((yyval.symVal) == NULL)
										{
											
											SymTable_insert(yytext, scope, yylineno, LOCALVAR, 1);
											(yyval.symVal) = SymTable_lookup_all((yyvsp[0].stringVal),func_scope,scope);
										}
										if((yyval.symVal) == SymError)
										{
											char error[100]; 
											sprintf(error,"Cannot access %s from this scope:", (yyvsp[0].stringVal));
											yyerror(error);
										}
								}
#line 1645 "parser.c"
    break;

  case 44: /* lvalue: LOCAL ID  */
#line 206 "parser.y"
                                                        { 
									(yyval.symVal) = SymTable_lookup_current((yyvsp[0].stringVal),scope);
									if((yyval.symVal) == NULL)
									{
										if(scope == 0)
										{
											SymTable_insert(yytext, scope, yylineno, GLOBAL, 1);
										}
										else
										{
											SymTable_insert(yytext, scope, yylineno, LOCALVAR, 1);
										}
										(yyval.symVal) = SymTable_lookup_current((yyvsp[0].stringVal),scope);
									}
								}
#line 1665 "parser.c"
    break;

  case 45: /* lvalue: DOUBLE_COLON ID  */
#line 222 "parser.y"
                                                        {
									(yyval.symVal) = SymTable_lookup_current((yyvsp[0].stringVal),0);
									if((yyval.symVal) == NULL)
									{
										char error[100]; 
										sprintf(error,"No global variable ::%s exists", (yyvsp[0].stringVal));
										yyerror(error);
									}
									}
#line 1679 "parser.c"
    break;

  case 46: /* lvalue: member  */
#line 231 "parser.y"
                                                { }
#line 1685 "parser.c"
    break;

  case 47: /* member: lvalue FULLSTOP ID  */
#line 234 "parser.y"
                                                                                                {
																		SymTable_lookup_all((yyvsp[0].stringVal),func_scope,scope); 
															}
#line 1693 "parser.c"
    break;

  case 48: /* member: lvalue LEFT_BRACKET expr RIGHT_BRACKET  */
#line 237 "parser.y"
                                                                                {  }
#line 1699 "parser.c"
    break;

  case 49: /* member: call FULLSTOP ID  */
#line 238 "parser.y"
                                                                                                        {
																 SymTable_lookup_all((yyvsp[0].stringVal),func_scope,scope); 
															}
#line 1707 "parser.c"
    break;

  case 50: /* member: call LEFT_BRACKET expr RIGHT_BRACKET  */
#line 241 "parser.y"
                                                                                {  }
#line 1713 "parser.c"
    break;

  case 51: /* call: call LEFT_PARENTHESIS elist RIGHT_PARENTHESIS  */
#line 245 "parser.y"
                                                                        {  }
#line 1719 "parser.c"
    break;

  case 52: /* call: lvalue callsufix  */
#line 246 "parser.y"
                                                                                                                {  }
#line 1725 "parser.c"
    break;

  case 53: /* call: LEFT_PARENTHESIS funcdef RIGHT_PARENTHESIS LEFT_PARENTHESIS elist RIGHT_PARENTHESIS  */
#line 247 "parser.y"
                                                                                                                                {  }
#line 1731 "parser.c"
    break;

  case 54: /* callsufix: normcall  */
#line 250 "parser.y"
                                                {  }
#line 1737 "parser.c"
    break;

  case 55: /* callsufix: methodcall  */
#line 251 "parser.y"
                                                        {  }
#line 1743 "parser.c"
    break;

  case 56: /* normcall: LEFT_PARENTHESIS elist RIGHT_PARENTHESIS  */
#line 254 "parser.y"
                                                                                {}
#line 1749 "parser.c"
    break;

  case 57: /* methodcall: DOUBLE_FULLSTOP ID LEFT_PARENTHESIS elist RIGHT_PARENTHESIS  */
#line 257 "parser.y"
                                                                                                { SymTable_lookup_all((yyvsp[-3].stringVal),func_scope,scope);  }
#line 1755 "parser.c"
    break;

  case 58: /* elist: expr elist_expressions  */
#line 261 "parser.y"
                                                                        { }
#line 1761 "parser.c"
    break;

  case 59: /* elist: %empty  */
#line 262 "parser.y"
                                 {}
#line 1767 "parser.c"
    break;

  case 60: /* elist_expressions: COMMA expr elist_expressions  */
#line 266 "parser.y"
                                                                { }
#line 1773 "parser.c"
    break;

  case 61: /* elist_expressions: %empty  */
#line 267 "parser.y"
                                          {}
#line 1779 "parser.c"
    break;

  case 62: /* objectdef: LEFT_BRACKET objectdef_expressions RIGHT_BRACKET  */
#line 271 "parser.y"
                                                                                        {  }
#line 1785 "parser.c"
    break;

  case 63: /* objectdef_expressions: elist  */
#line 274 "parser.y"
                                                                                        {  }
#line 1791 "parser.c"
    break;

  case 64: /* objectdef_expressions: indexed  */
#line 275 "parser.y"
                                                                                                                {  }
#line 1797 "parser.c"
    break;

  case 65: /* indexed: indexedelem indexed  */
#line 280 "parser.y"
                                                                        {  }
#line 1803 "parser.c"
    break;

  case 66: /* indexed: COMMA indexedelem indexed  */
#line 281 "parser.y"
                                                                        {  }
#line 1809 "parser.c"
    break;

  case 67: /* indexed: %empty  */
#line 282 "parser.y"
                                 {}
#line 1815 "parser.c"
    break;

  case 68: /* indexedelem: LEFT_BRACE expr COLON expr RIGHT_BRACE  */
#line 287 "parser.y"
                                                                        {  }
#line 1821 "parser.c"
    break;

  case 69: /* $@1: %empty  */
#line 290 "parser.y"
                                          {scope++;if(max_scope<scope){max_scope=scope;}}
#line 1827 "parser.c"
    break;

  case 70: /* block: LEFT_BRACE $@1 block_expressions RIGHT_BRACE  */
#line 290 "parser.y"
                                                                                                                       {SymTable_hide(scope);scope--;}
#line 1833 "parser.c"
    break;

  case 71: /* block_expressions: stmt block_expressions  */
#line 294 "parser.y"
                                                                {  }
#line 1839 "parser.c"
    break;

  case 72: /* block_expressions: %empty  */
#line 295 "parser.y"
                                         {}
#line 1845 "parser.c"
    break;

  case 73: /* $@2: %empty  */
#line 298 "parser.y"
                                        {}
#line 1851 "parser.c"
    break;

  case 74: /* $@3: %empty  */
#line 299 "parser.y"
                                                            { }
#line 1857 "parser.c"
    break;

  case 75: /* $@4: %empty  */
#line 301 "parser.y"
                                        {	
						func_scope = ++scope;
						push(func_scope);
					}
#line 1866 "parser.c"
    break;

  case 76: /* $@5: %empty  */
#line 306 "parser.y"
                                                         {scope--;}
#line 1872 "parser.c"
    break;

  case 77: /* funcdef: FUNCTION $@2 funcdef_expressions $@3 LEFT_PARENTHESIS $@4 idlist RIGHT_PARENTHESIS $@5 block  */
#line 307 "parser.y"
                                               {
						pop();	//Edw me stack prepei na to kanoume
						func_scope = top();
					}
#line 1881 "parser.c"
    break;

  case 78: /* funcdef_expressions: ID  */
#line 313 "parser.y"
                                 { 
							(yyval.symVal)=SymTable_lookup_current((yyvsp[0].stringVal),scope);
								 if((yyval.symVal)==NULL){
									SymTable_insert((yyvsp[0].stringVal), scope, yylineno,USERFUNC, 1);
									(yyval.symVal)=SymTable_lookup_current((yyvsp[0].stringVal),scope);
								 }else{
									if(is_library((yyvsp[0].stringVal))){
										char error[100]; 
										sprintf(error,"User function %s', collision with library function", (yyvsp[0].stringVal));
										yyerror(error);
									}else{
										char error[100]; 
										sprintf(error,"Collision with function named %s", (yyvsp[0].stringVal));
										yyerror(error);
									}
								 }
								}
#line 1903 "parser.c"
    break;

  case 79: /* funcdef_expressions: %empty  */
#line 330 "parser.y"
                                                  {	SymTable_insert(generate_unnamed_func(),scope,yylineno, USERFUNC,1);
							char func_name[100]; 
							sprintf(func_name, "$func%d",unnamedFunc -1);	
							(yyval.symVal) = SymTable_lookup_current(func_name,scope);
							}
#line 1913 "parser.c"
    break;

  case 80: /* const: number  */
#line 337 "parser.y"
                                                        {  }
#line 1919 "parser.c"
    break;

  case 81: /* const: STRING  */
#line 338 "parser.y"
                                                                {  }
#line 1925 "parser.c"
    break;

  case 82: /* const: TRUE  */
#line 339 "parser.y"
                                                                {  	}
#line 1931 "parser.c"
    break;

  case 83: /* const: FALSE  */
#line 340 "parser.y"
                                                                {  }
#line 1937 "parser.c"
    break;

  case 84: /* const: NIL  */
#line 341 "parser.y"
                                                                {  }
#line 1943 "parser.c"
    break;

  case 85: /* number: INTEGER  */
#line 344 "parser.y"
                                                        {  }
#line 1949 "parser.c"
    break;

  case 86: /* number: REAL  */
#line 345 "parser.y"
                                                                {  }
#line 1955 "parser.c"
    break;

  case 87: /* $@6: %empty  */
#line 348 "parser.y"
                                   { 	
							if(SymTable_lookup_current((yyvsp[0].stringVal),scope)==NULL){
								SymTable_insert((yyvsp[0].stringVal), scope, yylineno,FORMAL, 1);
							}else{
								char error[100]; 
										sprintf(error,"%s formal is already defined", (yyvsp[0].stringVal));
										yyerror(error);
							}

//Thimisoy na kaneis insert ta variables twn function
 }
#line 1971 "parser.c"
    break;

  case 89: /* $@7: %empty  */
#line 359 "parser.y"
                                                  {
									
									if(SymTable_lookup_current((yyvsp[0].stringVal),scope)==NULL){
										SymTable_insert((yyvsp[0].stringVal), scope, yylineno,FORMAL, 1);
									}else{
										char error[100]; 
										sprintf(error,"%s formal is already defined", (yyvsp[-1].stringVal));
										yyerror(error);
									}}
#line 1985 "parser.c"
    break;

  case 91: /* idlist: %empty  */
#line 370 "parser.y"
                                          {}
#line 1991 "parser.c"
    break;

  case 92: /* $@8: %empty  */
#line 374 "parser.y"
                                                                                {  }
#line 1997 "parser.c"
    break;

  case 94: /* ifstmt_expressions: ELSE stmt  */
#line 377 "parser.y"
                                                { }
#line 2003 "parser.c"
    break;

  case 95: /* ifstmt_expressions: %empty  */
#line 378 "parser.y"
                                          {}
#line 2009 "parser.c"
    break;

  case 96: /* $@9: %empty  */
#line 381 "parser.y"
                                                                    {loop_scope++;}
#line 2015 "parser.c"
    break;

  case 97: /* whilestmt: WHILE LEFT_PARENTHESIS expr RIGHT_PARENTHESIS $@9 stmt  */
#line 381 "parser.y"
                                                                                                {loop_scope--;  }
#line 2021 "parser.c"
    break;

  case 98: /* $@10: %empty  */
#line 385 "parser.y"
                                                                                                {loop_scope++;}
#line 2027 "parser.c"
    break;

  case 99: /* forstmt: FOR LEFT_PARENTHESIS elist SEMICOLON expr SEMICOLON elist RIGHT_PARENTHESIS $@10 stmt  */
#line 385 "parser.y"
                                                                                                                                {loop_scope--; printf("for (elist; expr; elist) stmt\n"); }
#line 2033 "parser.c"
    break;

  case 100: /* returnstmt: RETURN expr SEMICOLON  */
#line 387 "parser.y"
                                              {if (scope == 0){yyerror("You cannot return outside of function scope");}}
#line 2039 "parser.c"
    break;

  case 101: /* returnstmt: RETURN SEMICOLON  */
#line 388 "parser.y"
                                             {if (scope == 0){yyerror("You cannot return outside of function scope");}}
#line 2045 "parser.c"
    break;


#line 2049 "parser.c"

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

#line 391 "parser.y"



char * generate_unnamed_func(){
	char * name = malloc(1000);
	sprintf(name,"$func%d",unnamedFunc);
	unnamedFunc++;
	return name;
}

void print(int scope, int line){
	printf("scope %d on line %d \n",scope, line);
}

int main(int argc,char *argv[])
{
    if(argc > 1){
        yyin = fopen(argv[1],"r");
        if(yyin == NULL){
            perror("Error Opening file");
            return -1;
        }
    }
SymTable* table = symboltable_new();
// ScopeNode_print();
// SymTable_hide(0);

yyparse();
// ScopeNode_print();
print_sym_table(table,max_scope);

fclose(yyin);
}

void yyerror (char const *s)
{
	red();
    printf("ERROR:");
    reset();
    printf("%s Line: %d\n",s,yylineno);
}
