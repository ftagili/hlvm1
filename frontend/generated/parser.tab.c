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
#line 1 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../ast/ast.h"

void yyerror(const char *s);
int yylex(void);

#line 81 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"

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
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_BOOL_LITERAL = 4,               /* BOOL_LITERAL  */
  YYSYMBOL_STRING_LITERAL = 5,             /* STRING_LITERAL  */
  YYSYMBOL_CHAR_LITERAL = 6,               /* CHAR_LITERAL  */
  YYSYMBOL_HEX_LITERAL = 7,                /* HEX_LITERAL  */
  YYSYMBOL_BITS_LITERAL = 8,               /* BITS_LITERAL  */
  YYSYMBOL_DEC_LITERAL = 9,                /* DEC_LITERAL  */
  YYSYMBOL_IF = 10,                        /* IF  */
  YYSYMBOL_ELSE = 11,                      /* ELSE  */
  YYSYMBOL_WHILE = 12,                     /* WHILE  */
  YYSYMBOL_DO = 13,                        /* DO  */
  YYSYMBOL_BREAK = 14,                     /* BREAK  */
  YYSYMBOL_RETURN = 15,                    /* RETURN  */
  YYSYMBOL_EXTERN = 16,                    /* EXTERN  */
  YYSYMBOL_CLASS = 17,                     /* CLASS  */
  YYSYMBOL_PUBLIC = 18,                    /* PUBLIC  */
  YYSYMBOL_PRIVATE = 19,                   /* PRIVATE  */
  YYSYMBOL_BUILTIN_TYPE = 20,              /* BUILTIN_TYPE  */
  YYSYMBOL_PLUS = 21,                      /* PLUS  */
  YYSYMBOL_MINUS = 22,                     /* MINUS  */
  YYSYMBOL_STAR = 23,                      /* STAR  */
  YYSYMBOL_SLASH = 24,                     /* SLASH  */
  YYSYMBOL_PERCENT = 25,                   /* PERCENT  */
  YYSYMBOL_LT = 26,                        /* LT  */
  YYSYMBOL_GT = 27,                        /* GT  */
  YYSYMBOL_LE = 28,                        /* LE  */
  YYSYMBOL_GE = 29,                        /* GE  */
  YYSYMBOL_EQEQ = 30,                      /* EQEQ  */
  YYSYMBOL_NEQ = 31,                       /* NEQ  */
  YYSYMBOL_LBRACE = 32,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 33,                    /* RBRACE  */
  YYSYMBOL_LPAREN = 34,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 35,                    /* RPAREN  */
  YYSYMBOL_SEMICOLON = 36,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 37,                     /* COMMA  */
  YYSYMBOL_LBRACKET = 38,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 39,                  /* RBRACKET  */
  YYSYMBOL_ASSIGN = 40,                    /* ASSIGN  */
  YYSYMBOL_PLUS_ASSIGN = 41,               /* PLUS_ASSIGN  */
  YYSYMBOL_MINUS_ASSIGN = 42,              /* MINUS_ASSIGN  */
  YYSYMBOL_STAR_ASSIGN = 43,               /* STAR_ASSIGN  */
  YYSYMBOL_SLASH_ASSIGN = 44,              /* SLASH_ASSIGN  */
  YYSYMBOL_PERCENT_ASSIGN = 45,            /* PERCENT_ASSIGN  */
  YYSYMBOL_COLON = 46,                     /* COLON  */
  YYSYMBOL_DOT = 47,                       /* DOT  */
  YYSYMBOL_NEW = 48,                       /* NEW  */
  YYSYMBOL_AMPERSAND = 49,                 /* AMPERSAND  */
  YYSYMBOL_UPLUS = 50,                     /* UPLUS  */
  YYSYMBOL_UMINUS = 51,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 52,                  /* $accept  */
  YYSYMBOL_source = 53,                    /* source  */
  YYSYMBOL_sourceItemList = 54,            /* sourceItemList  */
  YYSYMBOL_sourceItem = 55,                /* sourceItem  */
  YYSYMBOL_funcDef = 56,                   /* funcDef  */
  YYSYMBOL_optImportSpec = 57,             /* optImportSpec  */
  YYSYMBOL_importSpec = 58,                /* importSpec  */
  YYSYMBOL_funcSignature = 59,             /* funcSignature  */
  YYSYMBOL_argList = 60,                   /* argList  */
  YYSYMBOL_argDefList = 61,                /* argDefList  */
  YYSYMBOL_argDef = 62,                    /* argDef  */
  YYSYMBOL_typeRef = 63,                   /* typeRef  */
  YYSYMBOL_statementBlock = 64,            /* statementBlock  */
  YYSYMBOL_statementList = 65,             /* statementList  */
  YYSYMBOL_statement = 66,                 /* statement  */
  YYSYMBOL_varDecl = 67,                   /* varDecl  */
  YYSYMBOL_varList = 68,                   /* varList  */
  YYSYMBOL_varItemList = 69,               /* varItemList  */
  YYSYMBOL_optAssign = 70,                 /* optAssign  */
  YYSYMBOL_ifStmt = 71,                    /* ifStmt  */
  YYSYMBOL_optElse = 72,                   /* optElse  */
  YYSYMBOL_whileStmt = 73,                 /* whileStmt  */
  YYSYMBOL_doWhileStmt = 74,               /* doWhileStmt  */
  YYSYMBOL_breakStmt = 75,                 /* breakStmt  */
  YYSYMBOL_returnStmt = 76,                /* returnStmt  */
  YYSYMBOL_exprStmt = 77,                  /* exprStmt  */
  YYSYMBOL_expr = 78,                      /* expr  */
  YYSYMBOL_argExprList = 79,               /* argExprList  */
  YYSYMBOL_exprList = 80,                  /* exprList  */
  YYSYMBOL_literal = 81,                   /* literal  */
  YYSYMBOL_classDef = 82,                  /* classDef  */
  YYSYMBOL_optBase = 83,                   /* optBase  */
  YYSYMBOL_memberList = 84,                /* memberList  */
  YYSYMBOL_member = 85,                    /* member  */
  YYSYMBOL_optModifier = 86,               /* optModifier  */
  YYSYMBOL_field = 87,                     /* field  */
  YYSYMBOL_optTypeRef = 88,                /* optTypeRef  */
  YYSYMBOL_fieldList = 89                  /* fieldList  */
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
#define YYLAST   363

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  52
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  38
/* YYNRULES -- Number of rules.  */
#define YYNRULES  102
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  181

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   306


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
      45,    46,    47,    48,    49,    50,    51
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    48,    48,    54,    55,    60,    62,    67,    71,    79,
      80,    85,    89,    97,   108,   109,   114,   116,   121,   130,
     132,   134,   139,   145,   146,   151,   153,   155,   157,   159,
     161,   163,   165,   170,   175,   180,   185,   194,   195,   200,
     206,   207,   212,   217,   222,   227,   229,   234,   241,   247,
     252,   257,   262,   267,   274,   278,   282,   287,   291,   297,
     301,   305,   309,   313,   317,   323,   327,   332,   338,   344,
     353,   361,   370,   379,   381,   383,   385,   389,   397,   398,
     403,   405,   410,   412,   414,   416,   418,   420,   427,   439,
     440,   449,   450,   455,   459,   467,   468,   470,   475,   483,
     484,   489,   493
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
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER",
  "BOOL_LITERAL", "STRING_LITERAL", "CHAR_LITERAL", "HEX_LITERAL",
  "BITS_LITERAL", "DEC_LITERAL", "IF", "ELSE", "WHILE", "DO", "BREAK",
  "RETURN", "EXTERN", "CLASS", "PUBLIC", "PRIVATE", "BUILTIN_TYPE", "PLUS",
  "MINUS", "STAR", "SLASH", "PERCENT", "LT", "GT", "LE", "GE", "EQEQ",
  "NEQ", "LBRACE", "RBRACE", "LPAREN", "RPAREN", "SEMICOLON", "COMMA",
  "LBRACKET", "RBRACKET", "ASSIGN", "PLUS_ASSIGN", "MINUS_ASSIGN",
  "STAR_ASSIGN", "SLASH_ASSIGN", "PERCENT_ASSIGN", "COLON", "DOT", "NEW",
  "AMPERSAND", "UPLUS", "UMINUS", "$accept", "source", "sourceItemList",
  "sourceItem", "funcDef", "optImportSpec", "importSpec", "funcSignature",
  "argList", "argDefList", "argDef", "typeRef", "statementBlock",
  "statementList", "statement", "varDecl", "varList", "varItemList",
  "optAssign", "ifStmt", "optElse", "whileStmt", "doWhileStmt",
  "breakStmt", "returnStmt", "exprStmt", "expr", "argExprList", "exprList",
  "literal", "classDef", "optBase", "memberList", "member", "optModifier",
  "field", "optTypeRef", "fieldList", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-96)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-21)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -96,    27,    64,   -96,    -8,    28,   -96,   -96,    62,   -96,
     -96,    30,     9,   -96,   -96,   -17,     1,    -7,    54,    34,
     -96,   -96,   -96,    25,    44,   -96,    79,   -96,   -96,    86,
      62,   -96,    50,     4,     0,   -96,   -96,   -96,   -96,   -96,
     -96,    52,    68,    71,    73,   154,   188,   188,   -96,   188,
     108,   109,     8,   -96,   -96,   -96,   -96,   -96,   -96,   -96,
     -96,   -96,   202,   -96,    78,    80,   -96,    18,   -96,   -96,
     -96,   -96,   -96,    94,   188,   188,   188,   188,   188,   188,
     188,   188,   188,   188,   103,   -96,   173,   -96,   229,    69,
      69,   256,    87,   -96,    82,    89,    92,   188,   188,   188,
     188,   188,   188,   188,   188,   188,   188,   188,   -96,   120,
     -96,    62,   -96,   -96,    93,   -96,   127,   316,    97,    96,
     111,   316,   316,   316,   316,   316,   316,   271,   286,   102,
     -96,   -96,   188,   188,   -96,   -96,   148,   -11,   -11,    69,
      69,    69,   -15,   -15,   -15,   -15,   -15,   -15,    -9,   -96,
     -96,    26,   -96,   188,   -96,   134,   134,   188,   117,   316,
      82,   188,   188,   -96,   150,   316,   153,   -96,   301,   -96,
     -96,   130,   128,   -96,   134,   -96,   133,   -96,   -96,   -96,
     -96
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     9,     1,     0,     0,     4,     5,     0,    10,
       6,     0,    89,    20,    19,     0,     0,     0,     0,     0,
      23,     8,     7,     0,     0,    11,     0,    90,    91,     0,
      14,    21,     0,    95,    74,    82,    83,    84,    85,    86,
      87,     0,     0,     0,     0,     0,     0,     0,    22,     0,
       0,     0,     0,    32,    24,    25,    26,    27,    28,    29,
      30,    31,     0,    75,     0,    15,    16,     0,    12,    96,
      97,    88,    92,     0,    78,    78,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    44,    74,    46,     0,    66,
      65,     0,    69,    67,    37,     0,    34,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    47,     0,
      13,     0,    18,    93,   100,    94,     0,    80,     0,    79,
       0,    48,    49,    50,    51,    52,    53,     0,     0,     0,
      45,    73,    78,     0,    35,    33,     0,    57,    58,    54,
      55,    56,    59,    60,    61,    62,    63,    64,    70,    17,
     101,     0,    76,     0,    77,     0,     0,     0,     0,    38,
      37,    78,    78,    98,     0,    81,    40,    42,     0,    68,
      36,     0,     0,   102,     0,    39,     0,    71,    72,    41,
      43
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -96,   -96,   -96,   -96,    98,   -96,   -96,   -96,   -96,   -96,
      59,    -6,   -10,   -96,   -95,   -96,   -96,   -96,    12,   -96,
     -96,   -96,   -96,   -96,   -96,   -96,   -29,   -74,   -96,   -96,
     -96,   -96,   -96,   -96,   -96,   -96,   -96,   -96
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     6,     7,     8,     9,    15,    64,    65,
      66,    52,    53,    29,    54,    55,    95,    96,   134,    56,
     175,    57,    58,    59,    60,    61,   117,   118,   119,    63,
      10,    19,    33,    72,    73,   115,   116,   151
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      62,   120,    16,   -20,    23,    22,    97,    98,    99,   100,
     101,    94,    99,   100,   101,    20,    88,    89,    90,    21,
      91,   112,    69,    70,    67,   161,    11,     3,    25,   162,
      26,    12,   109,    84,    74,    17,   109,    71,    75,    24,
      76,    77,    78,    79,    80,    81,    24,   121,   122,   123,
     124,   125,   126,   127,   128,    18,    24,    27,   158,    30,
     166,   167,   163,   164,    -2,    13,    28,   114,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   179,
       4,     5,    14,    31,    32,    68,    82,   171,   172,    34,
      35,    36,    37,    38,    39,    40,    41,    13,    42,    43,
      44,    45,    83,    20,   159,    67,    14,    46,    47,    85,
       4,    92,    93,   110,    14,   129,   109,   111,    20,    48,
      49,   132,   133,   148,   165,   135,    62,    62,   168,   136,
     150,    24,   152,   153,    50,    51,   157,    34,    35,    36,
      37,    38,    39,    40,    41,    62,    42,    43,    44,    45,
     154,   160,   169,   173,    14,    46,    47,    86,    35,    36,
      37,    38,    39,    40,   174,   177,    20,   178,    49,   180,
     149,   113,   170,     0,     0,    46,    47,     0,     0,     0,
       0,     0,    50,    51,     0,     0,     0,     0,    49,     0,
      87,    86,    35,    36,    37,    38,    39,    40,     0,     0,
       0,     0,    50,    51,     0,     0,     0,    74,     0,    46,
      47,    75,     0,    76,    77,    78,    79,    80,    81,     0,
       0,     0,    49,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,   107,     0,     0,    50,    51,   108,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   109,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,     0,     0,     0,     0,   130,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   109,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,     0,     0,
       0,   131,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   109,     0,     0,   155,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   109,     0,
       0,   156,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   109,     0,     0,   176,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   109,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   109
};

static const yytype_int16 yycheck[] =
{
      29,    75,     8,     3,     3,    15,    21,    22,    23,    24,
      25,     3,    23,    24,    25,    32,    45,    46,    47,    36,
      49,     3,    18,    19,    30,    34,    34,     0,    35,    38,
      37,     3,    47,    43,    34,     5,    47,    33,    38,    38,
      40,    41,    42,    43,    44,    45,    38,    76,    77,    78,
      79,    80,    81,    82,    83,    46,    38,     3,   132,    34,
     155,   156,    36,    37,     0,     3,    32,    73,    97,    98,
      99,   100,   101,   102,   103,   104,   105,   106,   107,   174,
      16,    17,    20,    39,     5,    35,    34,   161,   162,     3,
       4,     5,     6,     7,     8,     9,    10,     3,    12,    13,
      14,    15,    34,    32,   133,   111,    20,    21,    22,    36,
      16,     3,     3,    35,    20,    12,    47,    37,    32,    33,
      34,    34,    40,     3,   153,    36,   155,   156,   157,    37,
       3,    38,    35,    37,    48,    49,    34,     3,     4,     5,
       6,     7,     8,     9,    10,   174,    12,    13,    14,    15,
      39,     3,    35,     3,    20,    21,    22,     3,     4,     5,
       6,     7,     8,     9,    11,    35,    32,    39,    34,    36,
     111,    73,   160,    -1,    -1,    21,    22,    -1,    -1,    -1,
      -1,    -1,    48,    49,    -1,    -1,    -1,    -1,    34,    -1,
      36,     3,     4,     5,     6,     7,     8,     9,    -1,    -1,
      -1,    -1,    48,    49,    -1,    -1,    -1,    34,    -1,    21,
      22,    38,    -1,    40,    41,    42,    43,    44,    45,    -1,
      -1,    -1,    34,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    -1,    -1,    48,    49,    36,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    -1,    -1,    -1,    -1,    36,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    47,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    -1,    -1,
      -1,    35,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    47,    -1,    -1,    35,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    47,    -1,
      -1,    35,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    47,    -1,    -1,    35,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    47,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    47
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    53,    54,     0,    16,    17,    55,    56,    57,    58,
      82,    34,     3,     3,    20,    59,    63,     5,    46,    83,
      32,    36,    64,     3,    38,    35,    37,     3,    32,    65,
      34,    39,     5,    84,     3,     4,     5,     6,     7,     8,
       9,    10,    12,    13,    14,    15,    21,    22,    33,    34,
      48,    49,    63,    64,    66,    67,    71,    73,    74,    75,
      76,    77,    78,    81,    60,    61,    62,    63,    35,    18,
      19,    33,    85,    86,    34,    38,    40,    41,    42,    43,
      44,    45,    34,    34,    64,    36,     3,    36,    78,    78,
      78,    78,     3,     3,     3,    68,    69,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    36,    47,
      35,    37,     3,    56,    63,    87,    88,    78,    79,    80,
      79,    78,    78,    78,    78,    78,    78,    78,    78,    12,
      36,    35,    34,    40,    70,    36,    37,    78,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    78,     3,    62,
       3,    89,    35,    37,    39,    35,    35,    34,    79,    78,
       3,    34,    38,    36,    37,    78,    66,    66,    78,    35,
      70,    79,    79,     3,    11,    72,    35,    35,    39,    66,
      36
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    52,    53,    54,    54,    55,    55,    56,    56,    57,
      57,    58,    58,    59,    60,    60,    61,    61,    62,    63,
      63,    63,    64,    65,    65,    66,    66,    66,    66,    66,
      66,    66,    66,    67,    68,    69,    69,    70,    70,    71,
      72,    72,    73,    74,    75,    76,    76,    77,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    78,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    78,    78,    78,
      78,    78,    78,    78,    78,    78,    78,    78,    79,    79,
      80,    80,    81,    81,    81,    81,    81,    81,    82,    83,
      83,    84,    84,    85,    85,    86,    86,    86,    87,    88,
      88,    89,    89
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     3,     3,     0,
       1,     4,     6,     5,     0,     1,     1,     3,     2,     1,
       1,     3,     3,     0,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     1,     2,     4,     0,     2,     6,
       0,     2,     5,     7,     2,     3,     2,     2,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     2,     2,     2,     5,     2,
       3,     6,     6,     3,     1,     1,     4,     4,     0,     1,
       1,     3,     1,     1,     1,     1,     1,     1,     6,     0,
       2,     0,     2,     2,     2,     0,     1,     1,     3,     0,
       1,     1,     3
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
  case 2: /* source: sourceItemList  */
#line 49 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("source"); ast_add_child((yyval.node), (yyvsp[0].node)); ast_set_root((yyval.node)); }
#line 1324 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 3: /* sourceItemList: %empty  */
#line 54 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("items"); }
#line 1330 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 4: /* sourceItemList: sourceItemList sourceItem  */
#line 56 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-1].node); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1336 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 5: /* sourceItem: funcDef  */
#line 61 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1342 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 6: /* sourceItem: classDef  */
#line 63 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1348 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 7: /* funcDef: optImportSpec funcSignature statementBlock  */
#line 68 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("funcDef");
        if ((yyvsp[-2].node)) ast_add_child((yyval.node), (yyvsp[-2].node));
        ast_add_child((yyval.node), (yyvsp[-1].node)); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1356 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 8: /* funcDef: optImportSpec funcSignature SEMICOLON  */
#line 72 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("funcDecl");
        if ((yyvsp[-2].node)) ast_add_child((yyval.node), (yyvsp[-2].node));
        ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1364 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 9: /* optImportSpec: %empty  */
#line 79 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = NULL; }
#line 1370 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 10: /* optImportSpec: importSpec  */
#line 81 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1376 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 11: /* importSpec: EXTERN LPAREN STRING_LITERAL RPAREN  */
#line 86 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("import");
        ASTNode* dll = ast_create_leaf_token("dll", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), dll); }
#line 1384 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 12: /* importSpec: EXTERN LPAREN STRING_LITERAL COMMA STRING_LITERAL RPAREN  */
#line 90 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("import");
        ASTNode* dll = ast_create_leaf_token("dll", (yyvsp[-3].str)); free((yyvsp[-3].str));
        ASTNode* entry = ast_create_leaf_token("entry", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), dll); ast_add_child((yyval.node), entry); }
#line 1393 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 13: /* funcSignature: typeRef IDENTIFIER LPAREN argList RPAREN  */
#line 98 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("signature");
        ast_add_child((yyval.node), (yyvsp[-4].node));
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-3].str)); free((yyvsp[-3].str));
        ast_add_child((yyval.node), id);
        ast_add_child((yyval.node), (yyvsp[-1].node));
      }
#line 1404 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 14: /* argList: %empty  */
#line 108 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("args"); }
#line 1410 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 15: /* argList: argDefList  */
#line 110 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("args"); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1416 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 16: /* argDefList: argDef  */
#line 115 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("arglist"); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1422 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 17: /* argDefList: argDefList COMMA argDef  */
#line 117 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-2].node); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1428 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 18: /* argDef: typeRef IDENTIFIER  */
#line 122 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("arg");
        ast_add_child((yyval.node), (yyvsp[-1].node));
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str));
        ast_add_child((yyval.node), id);
      }
#line 1438 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 19: /* typeRef: BUILTIN_TYPE  */
#line 131 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("type", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1444 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 20: /* typeRef: IDENTIFIER  */
#line 133 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("typeRef", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1450 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 21: /* typeRef: typeRef LBRACKET RBRACKET  */
#line 135 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("array"); ast_add_child((yyval.node), (yyvsp[-2].node)); }
#line 1456 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 22: /* statementBlock: LBRACE statementList RBRACE  */
#line 140 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("block"); ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1462 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 23: /* statementList: %empty  */
#line 145 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("stmts"); }
#line 1468 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 24: /* statementList: statementList statement  */
#line 147 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-1].node); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1474 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 25: /* statement: varDecl  */
#line 152 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1480 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 26: /* statement: ifStmt  */
#line 154 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1486 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 27: /* statement: whileStmt  */
#line 156 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1492 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 28: /* statement: doWhileStmt  */
#line 158 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1498 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 29: /* statement: breakStmt  */
#line 160 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1504 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 30: /* statement: returnStmt  */
#line 162 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1510 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 31: /* statement: exprStmt  */
#line 164 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1516 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 32: /* statement: statementBlock  */
#line 166 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1522 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 33: /* varDecl: typeRef varList SEMICOLON  */
#line 171 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("vardecl"); ast_add_child((yyval.node), (yyvsp[-2].node)); ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1528 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 34: /* varList: varItemList  */
#line 176 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1534 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 35: /* varItemList: IDENTIFIER optAssign  */
#line 181 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("vars");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), (yyvsp[0].node));
      }
#line 1543 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 36: /* varItemList: varItemList COMMA IDENTIFIER optAssign  */
#line 186 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-3].node);
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), (yyvsp[0].node));
      }
#line 1552 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 37: /* optAssign: %empty  */
#line 194 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("noinit"); }
#line 1558 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 38: /* optAssign: ASSIGN expr  */
#line 196 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("assign"); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1564 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 39: /* ifStmt: IF LPAREN expr RPAREN statement optElse  */
#line 201 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("if"); ast_add_child((yyval.node), (yyvsp[-3].node)); ast_add_child((yyval.node), (yyvsp[-1].node)); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1570 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 40: /* optElse: %empty  */
#line 206 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("noelse"); }
#line 1576 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 41: /* optElse: ELSE statement  */
#line 208 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("else"); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1582 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 42: /* whileStmt: WHILE LPAREN expr RPAREN statement  */
#line 213 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("while"); ast_add_child((yyval.node), (yyvsp[-2].node)); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1588 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 43: /* doWhileStmt: DO statementBlock WHILE LPAREN expr RPAREN SEMICOLON  */
#line 218 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("doWhile"); ast_add_child((yyval.node), (yyvsp[-5].node)); ast_add_child((yyval.node), (yyvsp[-2].node)); }
#line 1594 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 44: /* breakStmt: BREAK SEMICOLON  */
#line 223 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("break"); }
#line 1600 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 45: /* returnStmt: RETURN expr SEMICOLON  */
#line 228 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("return"); ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1606 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 46: /* returnStmt: RETURN SEMICOLON  */
#line 230 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("return"); }
#line 1612 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 47: /* exprStmt: expr SEMICOLON  */
#line 235 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("exprstmt"); ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1618 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 48: /* expr: IDENTIFIER ASSIGN expr  */
#line 242 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("assign");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-2].str)); free((yyvsp[-2].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1626 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 49: /* expr: IDENTIFIER PLUS_ASSIGN expr  */
#line 248 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("compound_assign");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-2].str)); free((yyvsp[-2].str));
        ASTNode* op = ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1635 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 50: /* expr: IDENTIFIER MINUS_ASSIGN expr  */
#line 253 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("compound_assign");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-2].str)); free((yyvsp[-2].str));
        ASTNode* op = ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1644 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 51: /* expr: IDENTIFIER STAR_ASSIGN expr  */
#line 258 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("compound_assign");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-2].str)); free((yyvsp[-2].str));
        ASTNode* op = ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1653 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 52: /* expr: IDENTIFIER SLASH_ASSIGN expr  */
#line 263 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("compound_assign");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-2].str)); free((yyvsp[-2].str));
        ASTNode* op = ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1662 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 53: /* expr: IDENTIFIER PERCENT_ASSIGN expr  */
#line 268 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("compound_assign");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-2].str)); free((yyvsp[-2].str));
        ASTNode* op = ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1671 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 54: /* expr: expr STAR expr  */
#line 275 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1679 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 55: /* expr: expr SLASH expr  */
#line 279 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1687 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 56: /* expr: expr PERCENT expr  */
#line 283 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1695 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 57: /* expr: expr PLUS expr  */
#line 288 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1703 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 58: /* expr: expr MINUS expr  */
#line 292 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1711 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 59: /* expr: expr LT expr  */
#line 298 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1719 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 60: /* expr: expr GT expr  */
#line 302 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1727 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 61: /* expr: expr LE expr  */
#line 306 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1735 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 62: /* expr: expr GE expr  */
#line 310 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1743 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 63: /* expr: expr EQEQ expr  */
#line 314 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1751 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 64: /* expr: expr NEQ expr  */
#line 318 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("binop"); ast_add_child((yyval.node), (yyvsp[-2].node));
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1759 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 65: /* expr: MINUS expr  */
#line 324 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("unop");
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1767 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 66: /* expr: PLUS expr  */
#line 328 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("unop");
        ASTNode* op=ast_create_leaf_token("op", (yyvsp[-1].str)); free((yyvsp[-1].str));
        ast_add_child((yyval.node), op); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1775 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 67: /* expr: AMPERSAND IDENTIFIER  */
#line 333 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("address");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str));
        ast_add_child((yyval.node), id); }
#line 1783 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 68: /* expr: NEW IDENTIFIER LPAREN argExprList RPAREN  */
#line 339 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("new");
        ASTNode* id=ast_create_leaf_token("id", (yyvsp[-3].str)); free((yyvsp[-3].str));
        ast_add_child((yyval.node), id);
        ast_add_child((yyval.node), (yyvsp[-1].node));
      }
#line 1793 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 69: /* expr: NEW IDENTIFIER  */
#line 345 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("new");
        ASTNode* id=ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str));
        ASTNode* args=ast_create_node("args");
        ast_add_child((yyval.node), id);
        ast_add_child((yyval.node), args);
      }
#line 1804 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 70: /* expr: expr DOT IDENTIFIER  */
#line 354 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("fieldAccess");
        ASTNode* id=ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str));
        ast_add_child((yyval.node), (yyvsp[-2].node));
        ast_add_child((yyval.node), id);
      }
#line 1814 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 71: /* expr: expr DOT IDENTIFIER LPAREN argExprList RPAREN  */
#line 362 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("methodCall");
        ASTNode* id=ast_create_leaf_token("id", (yyvsp[-3].str)); free((yyvsp[-3].str));
        ast_add_child((yyval.node), (yyvsp[-5].node));
        ast_add_child((yyval.node), id);
        ast_add_child((yyval.node), (yyvsp[-1].node));
      }
#line 1825 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 72: /* expr: expr DOT IDENTIFIER LBRACKET argExprList RBRACKET  */
#line 371 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("memberIndex");
        ASTNode* id=ast_create_leaf_token("id", (yyvsp[-3].str)); free((yyvsp[-3].str));
        ast_add_child((yyval.node), (yyvsp[-5].node));
        ast_add_child((yyval.node), id);
        ast_add_child((yyval.node), (yyvsp[-1].node));
      }
#line 1836 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 73: /* expr: LPAREN expr RPAREN  */
#line 380 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-1].node); }
#line 1842 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 74: /* expr: IDENTIFIER  */
#line 382 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1848 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 75: /* expr: literal  */
#line 384 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 1854 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 76: /* expr: IDENTIFIER LPAREN argExprList RPAREN  */
#line 386 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("call");
        ASTNode* id=ast_create_leaf_token("id",(yyvsp[-3].str)); free((yyvsp[-3].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1862 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 77: /* expr: IDENTIFIER LBRACKET argExprList RBRACKET  */
#line 390 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("index");
        ASTNode* id=ast_create_leaf_token("id",(yyvsp[-3].str)); free((yyvsp[-3].str));
        ast_add_child((yyval.node), id); ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 1870 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 78: /* argExprList: %empty  */
#line 397 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("args"); }
#line 1876 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 79: /* argExprList: exprList  */
#line 399 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("args"); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1882 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 80: /* exprList: expr  */
#line 404 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("list"); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1888 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 81: /* exprList: exprList COMMA expr  */
#line 406 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-2].node); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1894 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 82: /* literal: BOOL_LITERAL  */
#line 411 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("bool", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1900 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 83: /* literal: STRING_LITERAL  */
#line 413 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("string", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1906 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 84: /* literal: CHAR_LITERAL  */
#line 415 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("char", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1912 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 85: /* literal: HEX_LITERAL  */
#line 417 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("hex", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1918 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 86: /* literal: BITS_LITERAL  */
#line 419 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("bits", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1924 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 87: /* literal: DEC_LITERAL  */
#line 421 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("dec", (yyvsp[0].str)); free((yyvsp[0].str)); }
#line 1930 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 88: /* classDef: CLASS IDENTIFIER optBase LBRACE memberList RBRACE  */
#line 428 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("class");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[-4].str)); free((yyvsp[-4].str));
        ast_add_child((yyval.node), id);
        if ((yyvsp[-3].node)) ast_add_child((yyval.node), (yyvsp[-3].node));
        ast_add_child((yyval.node), (yyvsp[-1].node));
      }
#line 1941 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 89: /* optBase: %empty  */
#line 439 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = NULL; }
#line 1947 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 90: /* optBase: COLON IDENTIFIER  */
#line 441 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("extends");
        ASTNode* base = ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str));
        ast_add_child((yyval.node), base);
      }
#line 1956 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 91: /* memberList: %empty  */
#line 449 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("members"); }
#line 1962 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 92: /* memberList: memberList member  */
#line 451 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-1].node); ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1968 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 93: /* member: optModifier funcDef  */
#line 456 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("member");
        if ((yyvsp[-1].node)) ast_add_child((yyval.node), (yyvsp[-1].node));
        ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1976 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 94: /* member: optModifier field  */
#line 460 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("member");
        if ((yyvsp[-1].node)) ast_add_child((yyval.node), (yyvsp[-1].node));
        ast_add_child((yyval.node), (yyvsp[0].node)); }
#line 1984 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 95: /* optModifier: %empty  */
#line 467 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = NULL; }
#line 1990 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 96: /* optModifier: PUBLIC  */
#line 469 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("modifier", "public"); }
#line 1996 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 97: /* optModifier: PRIVATE  */
#line 471 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_leaf_token("modifier", "private"); }
#line 2002 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 98: /* field: optTypeRef fieldList SEMICOLON  */
#line 476 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("field");
        if ((yyvsp[-2].node)) ast_add_child((yyval.node), (yyvsp[-2].node));
        ast_add_child((yyval.node), (yyvsp[-1].node)); }
#line 2010 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 99: /* optTypeRef: %empty  */
#line 483 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = NULL; }
#line 2016 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 100: /* optTypeRef: typeRef  */
#line 485 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[0].node); }
#line 2022 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 101: /* fieldList: IDENTIFIER  */
#line 490 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = ast_create_node("fieldlist");
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str));
        ast_add_child((yyval.node), id); }
#line 2030 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;

  case 102: /* fieldList: fieldList COMMA IDENTIFIER  */
#line 494 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"
      { (yyval.node) = (yyvsp[-2].node);
        ASTNode* id = ast_create_leaf_token("id", (yyvsp[0].str)); free((yyvsp[0].str));
        ast_add_child((yyval.node), id); }
#line 2038 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"
    break;


#line 2042 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.c"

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

#line 499 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"


int parse_error = 0;

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
    parse_error = 1;
}
