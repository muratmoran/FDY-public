/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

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

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0



/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     END = 258,
     PROGRAM = 259,
     PROCESS = 260,
     PROCEDURE = 261,
     ENDPROCEDURE = 262,
     FUNCTION = 263,
     ENDFUNCTION = 264,
     RULE = 265,
     ENDRULE = 266,
     RULESET = 267,
     ENDRULESET = 268,
     ALIAS = 269,
     ENDALIAS = 270,
     IF = 271,
     THEN = 272,
     ELSIF = 273,
     ELSE = 274,
     ENDIF = 275,
     SWITCH = 276,
     CASE = 277,
     ENDSWITCH = 278,
     FOR = 279,
     FORALL = 280,
     EXISTS = 281,
     IN = 282,
     DO = 283,
     ENDFOR = 284,
     ENDFORALL = 285,
     ENDEXISTS = 286,
     WHILE = 287,
     ENDWHILE = 288,
     RETURN = 289,
     TO = 290,
     bEGIN = 291,
     BY = 292,
     OLDEND = 293,
     LONGARROW = 294,
     DOTDOT = 295,
     ASSIGN = 296,
     CLEAR = 297,
     ERROR = 298,
     ASSERT = 299,
     PUT = 300,
     CONST = 301,
     TYPE = 302,
     VAR = 303,
     ENUM = 304,
     INTERLEAVED = 305,
     RECORD = 306,
     ARRAY = 307,
     OF = 308,
     ENDRECORD = 309,
     REAL = 310,
     EXTERN = 311,
     STARTSTATE = 312,
     ENDSTARTSTATE = 313,
     INVARIANT = 314,
     TRACEUNTIL = 315,
     STRING = 316,
     ID = 317,
     INTCONST = 318,
     FAIRNESS = 319,
     LIVENESS = 320,
     ALWAYS = 321,
     EVENTUALLY = 322,
     UNTIL = 323,
     FAILED = 324,
     UNFAIR = 325,
     LIVENESSSET = 326,
     ENDLIVENESSSET = 327,
     FAIRNESSSET = 328,
     ENDFAIRNESSSET = 329,
     SCALARSET = 330,
     ISMEMBER = 331,
     UNDEFINE = 332,
     ISUNDEFINED = 333,
     UNDEFINED = 334,
     UNION = 335,
     MULTISET = 336,
     MULTISETREMOVE = 337,
     MULTISETREMOVEPRED = 338,
     MULTISETADD = 339,
     MULTISETCOUNT = 340,
     CHOOSE = 341,
     ENDCHOOSE = 342,
     IMPLIES = 343,
     NOT = 344,
     GEQ = 345,
     NEQ = 346,
     LEQ = 347
   };
#endif
/* Tokens.  */
#define END 258
#define PROGRAM 259
#define PROCESS 260
#define PROCEDURE 261
#define ENDPROCEDURE 262
#define FUNCTION 263
#define ENDFUNCTION 264
#define RULE 265
#define ENDRULE 266
#define RULESET 267
#define ENDRULESET 268
#define ALIAS 269
#define ENDALIAS 270
#define IF 271
#define THEN 272
#define ELSIF 273
#define ELSE 274
#define ENDIF 275
#define SWITCH 276
#define CASE 277
#define ENDSWITCH 278
#define FOR 279
#define FORALL 280
#define EXISTS 281
#define IN 282
#define DO 283
#define ENDFOR 284
#define ENDFORALL 285
#define ENDEXISTS 286
#define WHILE 287
#define ENDWHILE 288
#define RETURN 289
#define TO 290
#define bEGIN 291
#define BY 292
#define OLDEND 293
#define LONGARROW 294
#define DOTDOT 295
#define ASSIGN 296
#define CLEAR 297
#define ERROR 298
#define ASSERT 299
#define PUT 300
#define CONST 301
#define TYPE 302
#define VAR 303
#define ENUM 304
#define INTERLEAVED 305
#define RECORD 306
#define ARRAY 307
#define OF 308
#define ENDRECORD 309
#define REAL 310
#define EXTERN 311
#define STARTSTATE 312
#define ENDSTARTSTATE 313
#define INVARIANT 314
#define TRACEUNTIL 315
#define STRING 316
#define ID 317
#define INTCONST 318
#define FAIRNESS 319
#define LIVENESS 320
#define ALWAYS 321
#define EVENTUALLY 322
#define UNTIL 323
#define FAILED 324
#define UNFAIR 325
#define LIVENESSSET 326
#define ENDLIVENESSSET 327
#define FAIRNESSSET 328
#define ENDFAIRNESSSET 329
#define SCALARSET 330
#define ISMEMBER 331
#define UNDEFINE 332
#define ISUNDEFINED 333
#define UNDEFINED 334
#define UNION 335
#define MULTISET 336
#define MULTISETREMOVE 337
#define MULTISETREMOVEPRED 338
#define MULTISETADD 339
#define MULTISETCOUNT 340
#define CHOOSE 341
#define ENDCHOOSE 342
#define IMPLIES 343
#define NOT 344
#define GEQ 345
#define NEQ 346
#define LEQ 347




/* Copy the first part of user declarations.  */
#line 75 "mu.y"


/* include files */
#include "mu.h"

/* global variables */
int enumval = 1;               /* current value for enum. */
int shiftenum=0;
enumtypedecl *enumdecl = NULL; /* old enumeration decl. */
bool hasreturn = FALSE;        /* whether currently-defined function has
				  a return statement yet. */
int localscope = 0;            /* all scopes within localscope will have
				* a scope value greater than localscope. */
bool sideeffects = FALSE;
typedecl *returntype = NULL;
static ste *curfields = NULL;
extern typedecl *switchtype;
extern int offset;
lexlist *not_yet_declared = NULL;
int paramclass = 0;
bool hasrule = FALSE;
bool has_startstate = FALSE;

/* variables for union */
static stelist *unionmembers = NULL;



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 318 "y.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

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
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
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
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1082

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  119
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  134
/* YYNRULES -- Number of rules.  */
#define YYNRULES  258
/* YYNRULES -- Number of states.  */
#define YYNSTATES  485

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   352

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,   104,    92,     2,
     109,   110,   102,   100,   108,   101,   118,   103,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    89,   105,
      94,    95,    96,    88,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   111,     2,   112,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   106,    91,   107,     2,     2,     2,     2,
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
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    90,    93,    97,    98,    99,   113,   114,
     115,   116,   117
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     4,     5,     6,    13,    16,    17,    20,
      23,    26,    30,    31,    33,    37,    41,    42,    46,    48,
      50,    52,    54,    56,    58,    60,    62,    64,    66,    67,
      73,    77,    80,    82,    86,    93,    94,    95,   102,   104,
     106,   107,   111,   114,   116,   117,   121,   125,   128,   136,
     144,   149,   154,   158,   162,   164,   166,   168,   172,   173,
     174,   178,   182,   185,   188,   191,   192,   193,   194,   195,
     209,   210,   219,   221,   223,   224,   225,   226,   227,   244,
     245,   256,   258,   260,   262,   263,   267,   270,   272,   276,
     277,   281,   282,   285,   288,   292,   295,   298,   299,   301,
     306,   310,   316,   320,   324,   328,   331,   335,   339,   343,
     347,   351,   355,   359,   363,   366,   369,   373,   377,   381,
     383,   385,   388,   393,   400,   404,   405,   412,   413,   420,
     422,   423,   424,   435,   437,   439,   441,   443,   447,   450,
     454,   456,   460,   462,   466,   473,   477,   479,   481,   483,
     486,   487,   488,   491,   492,   496,   499,   501,   503,   505,
     507,   509,   511,   513,   515,   517,   519,   521,   523,   525,
     527,   529,   531,   535,   539,   546,   548,   550,   553,   555,
     560,   563,   564,   570,   572,   574,   575,   576,   584,   586,
     588,   591,   592,   597,   598,   605,   607,   609,   612,   615,
     618,   625,   626,   627,   638,   645,   648,   652,   655,   658,
     659,   666,   668,   670,   674,   677,   681,   683,   687,   690,
     692,   693,   697,   700,   702,   704,   706,   708,   710,   712,
     714,   716,   717,   727,   729,   730,   732,   734,   737,   738,
     740,   741,   743,   744,   745,   752,   753,   760,   762,   764,
     765,   766,   776,   778,   780,   781,   788,   790,   792
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     120,     0,    -1,    -1,    -1,    -1,   121,   124,   122,   157,
     123,   231,    -1,   124,   125,    -1,    -1,    46,   126,    -1,
      47,   129,    -1,    48,   153,    -1,   126,   128,   127,    -1,
      -1,   105,    -1,    62,    89,   180,    -1,   129,   130,   127,
      -1,    -1,    62,    89,   131,    -1,   132,    -1,   133,    -1,
     136,    -1,   137,    -1,   138,    -1,   147,    -1,   149,    -1,
     150,    -1,   148,    -1,    62,    -1,    -1,    49,   134,   106,
     135,   107,    -1,   135,   108,    62,    -1,   135,    62,    -1,
      62,    -1,   180,    40,   180,    -1,    55,   109,    63,   108,
      63,   110,    -1,    -1,    -1,    51,   142,   139,   140,   143,
     141,    -1,    54,    -1,     3,    -1,    -1,   143,   127,   144,
      -1,   143,   127,    -1,   144,    -1,    -1,   145,    62,   146,
      -1,   108,    62,   146,    -1,    89,   131,    -1,    52,   142,
     111,   131,   112,    53,   131,    -1,    81,   142,   111,   180,
     112,    53,   131,    -1,    75,   113,   180,   114,    -1,    80,
     115,   151,   116,    -1,   151,   117,   152,    -1,   152,   117,
     152,    -1,    62,    -1,   149,    -1,   133,    -1,   153,   154,
     127,    -1,    -1,    -1,   155,    62,   156,    -1,   108,    62,
     156,    -1,    89,   131,    -1,   157,   158,    -1,   157,   164,
      -1,    -1,    -1,    -1,    -1,     6,    62,   159,   109,   171,
     110,   127,   160,   178,   161,   193,   163,   127,    -1,    -1,
      56,     6,    62,   162,   109,   171,   110,   127,    -1,     7,
      -1,     3,    -1,    -1,    -1,    -1,    -1,     8,    62,   165,
     109,   171,   110,   166,    89,   131,   127,   167,   178,   168,
     193,   170,   127,    -1,    -1,    56,     8,    62,   169,   109,
     171,   110,    89,   131,   127,    -1,     9,    -1,     3,    -1,
     172,    -1,    -1,   172,   127,   173,    -1,   172,   127,    -1,
     173,    -1,   172,   108,   173,    -1,    -1,    48,   174,   176,
      -1,    -1,   175,   176,    -1,    62,   177,    -1,   108,    62,
     177,    -1,    89,   131,    -1,   124,    36,    -1,    -1,    62,
      -1,   179,   111,   180,   112,    -1,   179,   118,    62,    -1,
     180,    88,   180,    89,   180,    -1,   180,    90,   180,    -1,
     180,    91,   180,    -1,   180,    92,   180,    -1,    93,   180,
      -1,   180,    94,   180,    -1,   180,    99,   180,    -1,   180,
      96,   180,    -1,   180,    97,   180,    -1,   180,    95,   180,
      -1,   180,    98,   180,    -1,   180,   100,   180,    -1,   180,
     101,   180,    -1,   100,   180,    -1,   101,   180,    -1,   180,
     102,   180,    -1,   180,   103,   180,    -1,   180,   104,   180,
      -1,    63,    -1,   179,    -1,    62,   187,    -1,    78,   109,
     179,   110,    -1,    76,   109,   179,   108,   131,   110,    -1,
     109,   180,   110,    -1,    -1,    25,   181,   190,   191,   180,
     185,    -1,    -1,    26,   182,   190,   191,   180,   186,    -1,
       1,    -1,    -1,    -1,    85,   109,   183,    62,    89,   179,
     108,   184,   180,   110,    -1,    30,    -1,     3,    -1,    31,
      -1,     3,    -1,   109,   188,   110,    -1,   109,   110,    -1,
     188,   108,   180,    -1,   180,    -1,   188,   108,    79,    -1,
      79,    -1,    62,    89,   131,    -1,    62,    41,   180,    35,
     180,   192,    -1,   189,   105,   190,    -1,   189,    -1,    28,
      -1,    89,    -1,    37,   180,    -1,    -1,    -1,   194,   195,
      -1,    -1,   195,   127,   196,    -1,   195,   127,    -1,   196,
      -1,   197,    -1,   198,    -1,   203,    -1,   205,    -1,   211,
      -1,   214,    -1,   215,    -1,   221,    -1,   222,    -1,   223,
      -1,   224,    -1,   229,    -1,   216,    -1,   217,    -1,   218,
      -1,   179,    41,   180,    -1,   179,    41,    79,    -1,    16,
     180,    17,   193,   200,   199,    -1,    20,    -1,     3,    -1,
     201,   200,    -1,   202,    -1,    18,   180,    17,   193,    -1,
      19,   193,    -1,    -1,    32,   180,   191,   193,   204,    -1,
      33,    -1,     3,    -1,    -1,    -1,    21,   180,   206,   207,
     209,   202,   208,    -1,    23,    -1,     3,    -1,   209,   210,
      -1,    -1,    22,   188,    89,   193,    -1,    -1,    24,   212,
     190,   191,   193,   213,    -1,    29,    -1,     3,    -1,    62,
     187,    -1,    42,   179,    -1,    77,   179,    -1,    84,   109,
     179,   108,   179,   110,    -1,    -1,    -1,    83,   109,   219,
      62,    89,   179,   220,   108,   180,   110,    -1,    82,   109,
     180,   108,   179,   110,    -1,    43,    61,    -1,    44,   180,
     238,    -1,    45,   180,    -1,    45,    61,    -1,    -1,    14,
     225,   227,   191,   193,   226,    -1,    15,    -1,     3,    -1,
     227,   127,   228,    -1,   227,   127,    -1,   227,   108,   228,
      -1,   228,    -1,    62,    89,   180,    -1,    34,   230,    -1,
     180,    -1,    -1,   232,   127,   231,    -1,   232,   127,    -1,
     232,    -1,   233,    -1,   240,    -1,   242,    -1,   249,    -1,
     252,    -1,     1,    -1,   245,    -1,    -1,    10,   235,   239,
     238,   237,   234,   178,   193,   236,    -1,    70,    -1,    -1,
      11,    -1,     3,    -1,   180,    39,    -1,    -1,    61,    -1,
      -1,    63,    -1,    -1,    -1,    14,   241,   227,   191,   231,
     226,    -1,    -1,    12,   243,   190,   191,   231,   244,    -1,
      13,    -1,     3,    -1,    -1,    -1,    86,   246,    62,    89,
     179,   247,   191,   231,   248,    -1,    87,    -1,     3,    -1,
      -1,    57,   250,   238,   178,   193,   251,    -1,    58,    -1,
       3,    -1,    59,   238,   180,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   193,   193,   195,   197,   193,   218,   219,   224,   225,
     226,   231,   232,   238,   244,   253,   254,   259,   282,   283,
     284,   285,   286,   287,   288,   289,   290,   295,   309,   308,
     332,   339,   347,   358,   366,   375,   384,   374,   399,   400,
     408,   413,   415,   421,   428,   428,   449,   455,   467,   481,
     493,   500,   507,   508,   512,   536,   540,   552,   555,   561,
     561,   579,   584,   596,   597,   598,   604,   608,   616,   603,
     628,   627,   644,   645,   651,   655,   659,   679,   650,   701,
     700,   731,   732,   737,   739,   744,   745,   746,   747,   759,
     758,   767,   767,   777,   802,   807,   820,   821,   828,   836,
     839,   848,   852,   855,   859,   863,   867,   871,   875,   879,
     883,   887,   891,   895,   899,   903,   907,   911,   915,   919,
     923,   927,   931,   935,   939,   942,   941,   948,   947,   953,
     959,   961,   958,   975,   976,   980,   981,   986,   988,   995,
     997,   999,  1001,  1011,  1020,  1029,  1038,  1051,  1052,  1057,
    1068,  1076,  1076,  1080,  1085,  1090,  1092,  1101,  1102,  1103,
    1104,  1105,  1106,  1107,  1108,  1109,  1110,  1111,  1112,  1113,
    1114,  1115,  1119,  1126,  1137,  1145,  1146,  1151,  1156,  1162,
    1169,  1172,  1177,  1184,  1185,  1191,  1197,  1190,  1208,  1209,
    1214,  1225,  1230,  1237,  1236,  1247,  1248,  1253,  1262,  1272,
    1282,  1290,  1292,  1289,  1303,  1310,  1316,  1322,  1324,  1331,
    1330,  1340,  1341,  1346,  1347,  1351,  1355,  1361,  1370,  1390,
    1393,  1399,  1404,  1406,  1412,  1413,  1414,  1415,  1416,  1419,
    1421,  1427,  1426,  1447,  1448,  1451,  1452,  1457,  1465,  1470,
    1473,  1483,  1486,  1492,  1491,  1500,  1499,  1507,  1508,  1514,
    1516,  1513,  1536,  1537,  1543,  1542,  1559,  1560,  1571
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "END", "PROGRAM", "PROCESS", "PROCEDURE",
  "ENDPROCEDURE", "FUNCTION", "ENDFUNCTION", "RULE", "ENDRULE", "RULESET",
  "ENDRULESET", "ALIAS", "ENDALIAS", "IF", "THEN", "ELSIF", "ELSE",
  "ENDIF", "SWITCH", "CASE", "ENDSWITCH", "FOR", "FORALL", "EXISTS", "IN",
  "DO", "ENDFOR", "ENDFORALL", "ENDEXISTS", "WHILE", "ENDWHILE", "RETURN",
  "TO", "bEGIN", "BY", "OLDEND", "LONGARROW", "DOTDOT", "ASSIGN", "CLEAR",
  "ERROR", "ASSERT", "PUT", "CONST", "TYPE", "VAR", "ENUM", "INTERLEAVED",
  "RECORD", "ARRAY", "OF", "ENDRECORD", "REAL", "EXTERN", "STARTSTATE",
  "ENDSTARTSTATE", "INVARIANT", "TRACEUNTIL", "STRING", "ID", "INTCONST",
  "FAIRNESS", "LIVENESS", "ALWAYS", "EVENTUALLY", "UNTIL", "FAILED",
  "UNFAIR", "LIVENESSSET", "ENDLIVENESSSET", "FAIRNESSSET",
  "ENDFAIRNESSSET", "SCALARSET", "ISMEMBER", "UNDEFINE", "ISUNDEFINED",
  "UNDEFINED", "UNION", "MULTISET", "MULTISETREMOVE", "MULTISETREMOVEPRED",
  "MULTISETADD", "MULTISETCOUNT", "CHOOSE", "ENDCHOOSE", "'?'", "':'",
  "IMPLIES", "'|'", "'&'", "NOT", "'<'", "'='", "'>'", "GEQ", "NEQ", "LEQ",
  "'+'", "'-'", "'*'", "'/'", "'%'", "';'", "'{'", "'}'", "','", "'('",
  "')'", "'['", "']'", "\"(\"", "\")\"", "\"{\"", "\"}\"", "\",\"", "'.'",
  "$accept", "prog", "@1", "@2", "@3", "decls", "decl", "constDecls",
  "semi", "constDecl", "typeDecls", "typeDecl", "typeExpr", "typeid",
  "enumtype", "@4", "enums", "subrangetype", "realtype", "recordtype",
  "@5", "@6", "endrecord", "optInterleaved", "fields", "field", "@7",
  "fieldtail", "arraytype", "multisettype", "scalarsettype", "uniontype",
  "unionlist", "unionlistelt", "varDecls", "varDecl", "@8", "vardecltail",
  "procDecls", "procDecl", "@9", "@10", "@11", "@12", "endprocedure",
  "funcDecl", "@13", "@14", "@15", "@16", "@17", "endfunction",
  "optformals", "formals", "formal", "@18", "@19", "formalrest",
  "formaltail", "optdecls", "designator", "expr", "@20", "@21", "@22",
  "@23", "endforall", "endexists", "actuals", "exprlist", "quantifier",
  "quantifiers", "do", "optBy", "optstmts", "@24", "stmts", "stmt",
  "assignment", "ifstmt", "endif", "optElses", "elsif", "optElse",
  "whilestmt", "endwhile", "switchstmt", "@25", "@26", "endswitch",
  "optCases", "case", "forstmt", "@27", "endfor", "proccall", "clearstmt",
  "undefinestmt", "multisetaddstmt", "multisetremovestmt", "@28", "@29",
  "errorstmt", "assertstmt", "putstmt", "aliasstmt", "@30", "endalias",
  "aliases", "alias", "returnstmt", "optretexpr", "rules", "rule",
  "simplerule", "@31", "optFair", "endrule", "optCondition", "optString",
  "optPriority", "aliasrule", "@32", "ruleset", "@33", "endruleset",
  "choose", "@34", "@35", "endchoose", "startstate", "@36",
  "endstartstate", "invariant", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,    63,    58,
     343,   124,    38,   344,    60,    61,    62,   345,   346,   347,
      43,    45,    42,    47,    37,    59,   123,   125,    44,    40,
      41,    91,    93,   348,   349,   350,   351,   352,    46
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,   119,   121,   122,   123,   120,   124,   124,   125,   125,
     125,   126,   126,   127,   128,   129,   129,   130,   131,   131,
     131,   131,   131,   131,   131,   131,   131,   132,   134,   133,
     135,   135,   135,   136,   137,   139,   140,   138,   141,   141,
     142,   143,   143,   143,   145,   144,   146,   146,   147,   148,
     149,   150,   151,   151,   152,   152,   152,   153,   153,   155,
     154,   156,   156,   157,   157,   157,   159,   160,   161,   158,
     162,   158,   163,   163,   165,   166,   167,   168,   164,   169,
     164,   170,   170,   171,   171,   172,   172,   172,   172,   174,
     173,   175,   173,   176,   177,   177,   178,   178,   179,   179,
     179,   180,   180,   180,   180,   180,   180,   180,   180,   180,
     180,   180,   180,   180,   180,   180,   180,   180,   180,   180,
     180,   180,   180,   180,   180,   181,   180,   182,   180,   180,
     183,   184,   180,   185,   185,   186,   186,   187,   187,   188,
     188,   188,   188,   189,   189,   190,   190,   191,   191,   192,
     192,   194,   193,   193,   195,   195,   195,   196,   196,   196,
     196,   196,   196,   196,   196,   196,   196,   196,   196,   196,
     196,   196,   197,   197,   198,   199,   199,   200,   200,   201,
     202,   202,   203,   204,   204,   206,   207,   205,   208,   208,
     209,   209,   210,   212,   211,   213,   213,   214,   215,   216,
     217,   219,   220,   218,   218,   221,   222,   223,   223,   225,
     224,   226,   226,   227,   227,   227,   227,   228,   229,   230,
     230,   231,   231,   231,   232,   232,   232,   232,   232,   232,
     232,   234,   233,   235,   235,   236,   236,   237,   237,   238,
     238,   239,   239,   241,   240,   243,   242,   244,   244,   246,
     247,   245,   248,   248,   250,   249,   251,   251,   252
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     0,     0,     0,     6,     2,     0,     2,     2,
       2,     3,     0,     1,     3,     3,     0,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     5,
       3,     2,     1,     3,     6,     0,     0,     6,     1,     1,
       0,     3,     2,     1,     0,     3,     3,     2,     7,     7,
       4,     4,     3,     3,     1,     1,     1,     3,     0,     0,
       3,     3,     2,     2,     2,     0,     0,     0,     0,    13,
       0,     8,     1,     1,     0,     0,     0,     0,    16,     0,
      10,     1,     1,     1,     0,     3,     2,     1,     3,     0,
       3,     0,     2,     2,     3,     2,     2,     0,     1,     4,
       3,     5,     3,     3,     3,     2,     3,     3,     3,     3,
       3,     3,     3,     3,     2,     2,     3,     3,     3,     1,
       1,     2,     4,     6,     3,     0,     6,     0,     6,     1,
       0,     0,    10,     1,     1,     1,     1,     3,     2,     3,
       1,     3,     1,     3,     6,     3,     1,     1,     1,     2,
       0,     0,     2,     0,     3,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     3,     6,     1,     1,     2,     1,     4,
       2,     0,     5,     1,     1,     0,     0,     7,     1,     1,
       2,     0,     4,     0,     6,     1,     1,     2,     2,     2,
       6,     0,     0,    10,     6,     2,     3,     2,     2,     0,
       6,     1,     1,     3,     2,     3,     1,     3,     2,     1,
       0,     3,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     0,     9,     1,     0,     1,     1,     2,     0,     1,
       0,     1,     0,     0,     6,     0,     6,     1,     1,     0,
       0,     9,     1,     1,     0,     6,     1,     1,     3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       2,     0,     7,     1,     3,    12,    16,    58,    65,     6,
       8,     9,    10,     4,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    63,    64,     0,    13,    11,     0,
      15,    57,     0,    66,    74,     0,     0,   229,   234,   245,
     243,   254,   240,   249,     5,   223,   224,   225,   226,   230,
     227,   228,   129,   125,   127,    98,   119,     0,     0,     0,
       0,     0,     0,     0,   120,    14,    28,    40,    40,     0,
      98,     0,     0,    40,    17,    18,    19,    20,    21,    22,
      23,    26,    24,    25,     0,     0,     0,    60,     0,     0,
      70,    79,   233,   242,     0,     0,   240,   239,     0,     0,
       0,     0,     0,     0,   121,     0,     0,   130,   105,   114,
     115,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      35,     0,     0,     0,     0,     0,     0,    62,     0,    84,
      84,     0,     0,   241,   240,     0,   146,     0,     0,     0,
     216,    97,   258,     0,   221,     0,     0,   142,   138,   140,
       0,    98,     0,     0,     0,   124,     0,   100,     0,   102,
     103,   104,   106,   110,   108,   109,   111,   107,   112,   113,
     116,   117,   118,     0,    36,     0,     0,     0,    54,    56,
      55,     0,     0,     0,    33,    61,    89,     0,    83,    87,
       0,     0,    84,    84,     0,     0,     0,     0,   147,   148,
       0,     0,     0,   214,     0,     0,   151,     0,     0,     0,
       0,   137,     0,   122,     0,    99,     0,    32,     0,    44,
       0,     0,    50,    51,     0,     0,     0,     0,     0,    91,
      86,     0,    92,    75,     0,     0,     0,   231,     0,   143,
     145,     0,   217,   215,   213,     0,    96,     0,     0,   250,
       0,     0,   141,   139,     0,     0,   101,    31,    29,     0,
       0,    43,     0,     0,     0,    52,    53,     0,    90,    67,
      88,    85,     0,     0,    93,     0,     0,     0,   237,    97,
       0,   248,   247,   246,   212,   211,   244,   257,   256,   255,
     209,     0,     0,   193,     0,     0,     0,     0,     0,     0,
      98,     0,     0,     0,     0,     0,   152,   156,   157,   158,
     159,   160,   161,   162,   163,   169,   170,   171,   164,   165,
     166,   167,   168,     0,   134,   133,   126,   136,   135,   128,
     123,     0,    30,    39,    38,    42,    37,     0,     0,    34,
       0,    97,    95,     0,     0,    71,     0,   151,   150,     0,
       0,   185,     0,     0,   219,   218,   198,   205,   240,   208,
     207,   197,   199,     0,   201,     0,     0,   155,     0,   131,
      41,     0,     0,    45,    48,    49,    68,    94,     0,     0,
       0,     0,   144,     0,   151,   186,     0,   151,   206,     0,
       0,     0,   173,   172,   154,     0,     0,    47,     0,   151,
      76,    80,   236,   235,   232,   149,   151,   181,   191,   151,
       0,     0,     0,     0,   253,   252,   251,     0,    46,     0,
      97,     0,     0,   151,     0,   181,   178,   181,     0,   184,
     183,   182,     0,     0,     0,   132,    73,    72,     0,    77,
     210,     0,   180,   176,   175,   174,   177,     0,     0,   190,
     196,   195,   194,   204,   202,   200,    69,   151,   151,     0,
     189,   188,   187,     0,     0,   179,   151,     0,    82,    81,
       0,   192,     0,    78,   203
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     1,     2,     8,    23,   215,     9,    10,   213,    15,
      11,    17,    74,    75,    76,   129,   228,    77,    78,    79,
     184,   229,   346,   130,   270,   271,   272,   383,    80,    81,
      82,    83,   191,   192,    12,    18,    19,    87,    13,    24,
      88,   351,   409,   141,   448,    25,    89,   285,   430,   467,
     142,   480,   197,   198,   199,   237,   200,   242,   284,   216,
      64,    84,   101,   102,   164,   406,   336,   339,   104,   160,
     146,   147,   210,   392,   257,   258,   316,   317,   318,   319,
     455,   434,   435,   436,   320,   441,   321,   395,   418,   472,
     437,   459,   322,   362,   462,   323,   324,   325,   326,   327,
     400,   473,   328,   329,   330,   331,   359,   296,   149,   150,
     332,   365,    44,    45,    46,   289,    93,   414,   247,    98,
     144,    47,    95,    48,    94,   293,    49,    99,   333,   426,
      50,    96,   299,    51
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -348
static const yytype_int16 yypact[] =
{
    -348,    33,  -348,  -348,   248,  -348,  -348,  -348,  -348,  -348,
     -18,    43,    89,    18,   120,    56,   135,    56,    56,   138,
     167,   177,   134,   148,  -348,  -348,   140,  -348,  -348,   488,
    -348,  -348,   -43,  -348,  -348,   186,   208,  -348,   211,  -348,
    -348,  -348,   212,  -348,  -348,    56,  -348,  -348,  -348,  -348,
    -348,  -348,  -348,  -348,  -348,   166,  -348,   183,   188,   193,
     140,   140,   140,   140,   -70,   933,  -348,  -348,  -348,   195,
     103,   206,   210,  -348,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,  -348,  -348,  -348,   740,   488,   252,  -348,   217,   220,
    -348,  -348,  -348,   258,   269,   271,   212,  -348,   140,   273,
     680,   269,   269,    54,  -348,   277,   277,  -348,   301,  -348,
    -348,   844,   140,   278,   140,   140,   140,   140,   140,   140,
     140,   140,   140,   140,   140,   140,   140,   140,   140,   235,
    -348,   231,   280,   140,    -9,   233,   140,  -348,   -43,    -6,
      -6,   236,   241,  -348,   212,   -14,   247,    -7,   264,    30,
    -348,   184,   933,   266,  -348,    -7,    -7,  -348,  -348,   933,
      62,  -348,    66,   126,   294,  -348,   806,  -348,   916,   965,
     978,   301,   751,   751,   751,   751,   751,   751,   205,   205,
    -348,  -348,  -348,   296,  -348,   488,   253,   785,  -348,  -348,
    -348,    72,   246,   140,   933,  -348,  -348,   254,   -37,  -348,
     303,   259,    -6,    -6,   346,   140,   488,   269,  -348,  -348,
     148,   140,   271,   271,   148,   199,    12,   277,   140,   140,
     227,  -348,   488,  -348,   279,  -348,   140,  -348,   -23,  -348,
     263,   313,  -348,  -348,    -9,    -9,   825,   303,    56,   329,
      -6,    36,  -348,  -348,   275,   276,   723,  -348,   406,  -348,
    -348,   124,   933,  -348,  -348,    42,  -348,    25,   708,   -70,
     514,   539,  -348,   933,   300,   277,   950,  -348,  -348,   317,
      10,  -348,   325,   353,   302,  -348,  -348,   360,  -348,  -348,
    -348,  -348,   488,   349,  -348,   326,    56,   327,  -348,   184,
     140,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,   140,   140,  -348,   140,   453,   277,   356,   140,   237,
     166,   277,   305,   309,   310,   -30,    56,  -348,  -348,  -348,
    -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,  -348,  -348,    -7,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,    67,  -348,  -348,  -348,   363,  -348,    37,   488,  -348,
     488,   184,  -348,    36,   488,  -348,   488,   170,   706,   271,
     558,   933,   269,   616,   933,  -348,   -70,  -348,   768,  -348,
     933,  -348,   -70,   140,  -348,   277,   358,   708,   148,  -348,
    -348,   488,   364,  -348,  -348,  -348,  -348,  -348,    56,    56,
     203,   140,  -348,    30,   179,  -348,    -7,    26,  -348,   895,
     365,   143,  -348,   933,  -348,    17,   140,  -348,    37,   149,
    -348,  -348,  -348,  -348,  -348,   933,   133,   239,  -348,    22,
      28,   277,   351,   277,  -348,  -348,  -348,   861,  -348,   257,
     184,    42,   140,    29,   147,   239,  -348,   250,    31,  -348,
    -348,  -348,   132,   277,   156,  -348,  -348,  -348,    56,  -348,
    -348,   575,  -348,  -348,  -348,  -348,  -348,   498,    40,  -348,
    -348,  -348,  -348,  -348,   -70,  -348,  -348,   201,   179,    45,
    -348,  -348,  -348,   330,   218,  -348,   168,   140,  -348,  -348,
      56,  -348,   878,  -348,  -348
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -348,  -348,  -348,  -348,  -348,   433,  -348,  -348,   -15,  -348,
    -348,  -348,   -63,  -348,  -125,  -348,  -348,  -348,  -348,  -348,
    -348,  -348,  -348,    39,  -348,    97,  -348,    41,  -348,  -348,
    -111,  -348,  -348,    76,  -348,  -348,  -348,   306,  -348,  -348,
    -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,  -348,  -126,  -348,    77,  -348,  -348,   213,    92,  -284,
     -89,   -25,  -348,  -348,  -348,  -348,  -348,  -348,   151,    -4,
    -348,   -94,  -137,  -348,  -347,  -348,  -348,    71,  -348,  -348,
    -348,    34,  -348,    20,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,  -348,  -348,  -348,  -348,  -348,  -348,    32,   107,   111,
    -348,  -348,   -96,  -348,  -348,  -348,  -348,  -348,  -348,   -90,
    -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,  -348,
    -348,  -348,  -348,  -348
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -239
static const yytype_int16 yytable[] =
{
      28,    65,    30,    31,   154,   357,   151,   155,   156,   189,
     390,   376,   214,   343,   201,  -153,   162,   163,   218,   219,
     424,   208,   137,   190,    20,  -153,    21,   205,   297,  -153,
     100,   439,  -153,     3,   460,   108,   109,   110,   111,   267,
      66,   112,   196,   470,    14,   294,    85,   417,   113,  -153,
     420,  -153,  -153,   188,   204,    52,   -91,   295,   208,  -153,
     461,   440,   429,   471,   344,    86,    71,   386,    27,   431,
    -153,   239,   438,   152,    22,   206,   244,   245,   159,    53,
      54,   112,   209,   298,   268,   269,   452,   166,   113,   168,
     169,   170,   171,   172,   173,   174,   175,   176,   177,   178,
     179,   180,   181,   182,   425,    16,   -27,   131,   187,   189,
     189,   194,   135,   250,   251,    27,    55,    56,   255,   209,
     474,   475,   230,   190,   190,   282,   381,   291,   259,   481,
      57,   -27,    58,   157,   476,    27,  -153,   292,   212,    59,
      35,    52,    36,   249,   283,   382,   449,    60,  -153,    37,
     453,   -59,  -153,   220,    61,    62,  -153,   -27,    38,   264,
      39,    27,    40,    63,   158,    53,    54,   454,   236,   315,
     220,  -153,   221,  -153,   222,   379,   341,   112,   112,   246,
     248,  -153,  -153,   240,   113,   113,   252,  -153,   233,   234,
    -153,  -153,   -27,   260,   261,   263,   378,  -153,  -153,  -153,
      32,   266,    55,    56,  -153,    41,   412,    42,   -27,    26,
    -153,   -27,   103,   -27,   413,   -27,    57,   366,    58,   352,
      -7,   478,   372,   279,    29,    59,   397,   479,    52,    33,
      -7,    -7,    -7,    60,    43,   256,   223,   112,    52,    34,
      61,    62,   463,   112,   113,     5,     6,     7,    90,    63,
     113,   423,    53,    54,   112,   345,   416,   432,   433,   419,
     446,   113,    53,    54,   447,   358,   465,   112,   396,   433,
      91,   355,   457,    97,   113,   103,   360,   361,   398,   363,
     364,    92,   405,   368,   370,   384,   401,   385,   315,    55,
      56,   388,   105,   389,     5,     6,     7,   106,   369,    55,
      56,   377,   107,    57,   132,    58,   262,   126,   127,   128,
     275,   276,    59,    57,   138,    58,   280,   281,   407,   133,
      60,   143,    59,   253,   254,   134,   139,    61,    62,   140,
      60,   145,   442,   148,   444,   153,    63,    61,    62,   161,
     167,   183,   185,   186,   193,   202,    63,    52,   399,  -238,
     203,   403,   207,   211,   464,   217,   224,  -238,   227,    52,
    -238,   231,  -238,   235,   238,   241,   415,  -238,   265,   243,
    -238,    53,    54,   410,   411,   273,   274,   196,  -238,   342,
    -238,   427,  -238,    53,    54,   286,   287,   347,  -238,  -238,
    -238,  -238,  -238,  -238,  -238,   118,   119,   120,   121,   122,
     123,   124,   125,   126,   127,   128,   348,   451,    55,    56,
     340,   353,   349,   350,   373,   354,   356,   367,   374,   375,
      55,    56,    57,  -238,    58,   -44,   408,   422,  -238,  -238,
    -238,    59,   159,   466,    57,     4,    58,   402,   477,    60,
     443,   290,   380,    59,   195,   387,    61,    62,   404,   428,
     278,    60,   482,   469,    52,    63,  -220,   458,    61,    62,
    -220,   371,  -220,   450,  -220,   483,   393,    63,  -220,   456,
       0,  -220,  -220,  -220,     0,  -220,  -220,     0,    53,    54,
       0,     0,  -220,     0,     0,     0,  -220,     0,     0,    52,
       0,     0,     0,     0,   114,     0,   115,   116,   117,    52,
     118,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,  -220,     0,    53,    54,    55,    56,   334,     0,     0,
       0,     0,     0,    53,    54,     0,     0,     0,     0,    57,
       0,    58,     0,     0,     0,     0,     0,    66,    59,    67,
      68,     0,   337,    69,   335,     0,    60,     0,     0,     0,
      70,    56,     0,    61,    62,     0,     0,     0,  -220,     0,
      55,    56,    63,    71,    57,     0,    58,     0,    72,    73,
     338,     0,     0,    59,    57,   394,    58,   157,     0,     0,
       0,    60,     0,    59,     0,     0,     0,     0,    61,    62,
       0,    60,   468,     0,     0,     0,     0,    63,    61,    62,
       0,     0,   114,     0,   115,   116,   117,    63,   118,   119,
     120,   121,   122,   123,   124,   125,   126,   127,   128,     0,
       0,     0,     0,     0,     0,     0,     0,   114,     0,   115,
     116,   117,     0,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   208,     0,   114,     0,   115,   116,
     117,     0,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   114,     0,   115,   116,   117,     0,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,   128,
    -222,    37,     0,  -222,     0,     0,     0,     0,     0,     0,
      38,     0,    39,  -222,    40,  -222,     0,     0,     0,     0,
       0,     0,     0,     0,   114,   209,   115,   116,   117,     0,
     118,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,     0,   300,     0,   301,     0,     0,     0,     0,   302,
       0,     0,   303,     0,     0,     0,     0,    41,     0,    42,
     304,     0,   305,   391,     0,     0,     0,     0,     0,     0,
     306,   307,   308,   309,     0,     0,     0,     0,     0,     0,
       0,     0,   288,     0,     0,     0,    43,  -222,     0,     0,
     310,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     136,     0,     0,     0,     0,   311,     0,     0,     0,     0,
     312,   313,   314,     0,   114,     0,   115,   116,   117,     0,
     118,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,   114,     0,   115,   116,   117,     0,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   114,    97,
     115,   116,   117,     0,   118,   119,   120,   121,   122,   123,
     124,   125,   126,   127,   128,  -239,  -239,  -239,  -239,  -239,
    -239,   124,   125,   126,   127,   128,   114,     0,   115,   116,
     117,     0,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   114,     0,   115,   116,   117,     0,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,   128,
       0,     0,     0,     0,   114,     0,   115,   116,   117,   232,
     118,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,     0,     0,   114,     0,   115,   116,   117,   225,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,   128,
       0,     0,   114,     0,   115,   116,   117,   277,   118,   119,
     120,   121,   122,   123,   124,   125,   126,   127,   128,   114,
       0,   115,   116,   117,   165,   118,   119,   120,   121,   122,
     123,   124,   125,   126,   127,   128,   114,     0,   115,   116,
     117,   445,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   114,     0,   115,   116,   117,   484,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,   128,
       0,     0,     0,   421,   114,   226,   115,   116,   117,     0,
     118,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,   114,     0,   115,   116,   117,     0,   118,   119,   120,
     121,   122,   123,   124,   125,   126,   127,   128,  -239,     0,
     115,   116,   117,     0,   118,   119,   120,   121,   122,   123,
     124,   125,   126,   127,   128,  -239,   116,   117,     0,   118,
     119,   120,   121,   122,   123,   124,   125,   126,   127,   128,
     117,     0,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128
};

static const yytype_int16 yycheck[] =
{
      15,    26,    17,    18,   100,   289,    96,   101,   102,   134,
     357,    41,   149,     3,   140,     3,   105,   106,   155,   156,
       3,    28,    85,   134,     6,     3,     8,    41,     3,     3,
      45,     3,     3,     0,     3,    60,    61,    62,    63,    62,
      49,   111,    48,     3,    62,     3,    89,   394,   118,    20,
     397,    29,    23,    62,   144,     1,    62,    15,    28,    33,
      29,    33,   409,    23,    54,   108,    75,   351,   105,   416,
      58,   108,   419,    98,    56,    89,   202,   203,   103,    25,
      26,   111,    89,    58,   107,   108,   433,   112,   118,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,    87,    62,     3,    68,   133,   234,
     235,   136,    73,   207,   210,   105,    62,    63,   214,    89,
     467,   468,   185,   234,   235,    89,    89,     3,   217,   476,
      76,    28,    78,    79,    89,   105,     3,    13,   108,    85,
       6,     1,     8,   206,   108,   108,   430,    93,    15,     1,
       3,    62,     3,   108,   100,   101,     7,    54,    10,   222,
      12,   105,    14,   109,   110,    25,    26,    20,   193,   258,
     108,     3,   110,     3,   108,   108,   265,   111,   111,   204,
     205,    11,     3,   198,   118,   118,   211,    19,   116,   117,
      22,    23,    89,   218,   219,   220,   333,    18,    19,    20,
      62,   226,    62,    63,     3,    57,     3,    59,   105,    89,
       9,   108,   109,   110,    11,   112,    76,   306,    78,   282,
      36,     3,   311,   238,    89,    85,   363,     9,     1,    62,
      46,    47,    48,    93,    86,    36,   110,   111,     1,    62,
     100,   101,   110,   111,   118,    46,    47,    48,    62,   109,
     118,   108,    25,    26,   111,   270,   393,    18,    19,   396,
       3,   118,    25,    26,     7,   290,   110,   111,   362,    19,
      62,   286,    22,    61,   118,   109,   301,   302,   368,   304,
     305,    70,   378,   308,   309,   348,   375,   350,   377,    62,
      63,   354,   109,   356,    46,    47,    48,   109,    61,    62,
      63,   316,   109,    76,   109,    78,    79,   102,   103,   104,
     234,   235,    85,    76,    62,    78,   239,   240,   381,   113,
      93,    63,    85,   212,   213,   115,   109,   100,   101,   109,
      93,    62,   421,    62,   423,    62,   109,   100,   101,    62,
      62,   106,   111,    63,   111,   109,   109,     1,   373,     3,
     109,   376,   105,    89,   443,    89,    62,    11,    62,     1,
      14,   108,    16,   117,   110,    62,   391,    21,    89,   110,
      24,    25,    26,   388,   389,   112,    63,    48,    32,    62,
      34,   406,    36,    25,    26,   110,   110,    62,    42,    43,
      44,    45,    46,    47,    48,    94,    95,    96,    97,    98,
      99,   100,   101,   102,   103,   104,    53,   432,    62,    63,
     110,    62,   110,    53,   109,    89,    89,    61,   109,   109,
      62,    63,    76,    77,    78,    62,    62,    62,    82,    83,
      84,    85,   457,   448,    76,     2,    78,    79,   108,    93,
      89,    35,   345,    85,   138,   353,   100,   101,   377,   408,
     237,    93,   477,   457,     1,   109,     3,   437,   100,   101,
       7,   310,     9,   431,    11,   480,   359,   109,    15,   435,
      -1,    18,    19,    20,    -1,    22,    23,    -1,    25,    26,
      -1,    -1,    29,    -1,    -1,    -1,    33,    -1,    -1,     1,
      -1,    -1,    -1,    -1,    88,    -1,    90,    91,    92,     1,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,    58,    -1,    25,    26,    62,    63,     3,    -1,    -1,
      -1,    -1,    -1,    25,    26,    -1,    -1,    -1,    -1,    76,
      -1,    78,    -1,    -1,    -1,    -1,    -1,    49,    85,    51,
      52,    -1,     3,    55,    30,    -1,    93,    -1,    -1,    -1,
      62,    63,    -1,   100,   101,    -1,    -1,    -1,   105,    -1,
      62,    63,   109,    75,    76,    -1,    78,    -1,    80,    81,
      31,    -1,    -1,    85,    76,    17,    78,    79,    -1,    -1,
      -1,    93,    -1,    85,    -1,    -1,    -1,    -1,   100,   101,
      -1,    93,    17,    -1,    -1,    -1,    -1,   109,   100,   101,
      -1,    -1,    88,    -1,    90,    91,    92,   109,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   103,   104,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,    -1,    90,
      91,    92,    -1,    94,    95,    96,    97,    98,    99,   100,
     101,   102,   103,   104,    28,    -1,    88,    -1,    90,    91,
      92,    -1,    94,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104,    88,    -1,    90,    91,    92,    -1,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
       0,     1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,
      10,    -1,    12,    13,    14,    15,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    88,    89,    90,    91,    92,    -1,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,    -1,    14,    -1,    16,    -1,    -1,    -1,    -1,    21,
      -1,    -1,    24,    -1,    -1,    -1,    -1,    57,    -1,    59,
      32,    -1,    34,    37,    -1,    -1,    -1,    -1,    -1,    -1,
      42,    43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    39,    -1,    -1,    -1,    86,    87,    -1,    -1,
      62,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      40,    -1,    -1,    -1,    -1,    77,    -1,    -1,    -1,    -1,
      82,    83,    84,    -1,    88,    -1,    90,    91,    92,    -1,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,    88,    -1,    90,    91,    92,    -1,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,    88,    61,
      90,    91,    92,    -1,    94,    95,    96,    97,    98,    99,
     100,   101,   102,   103,   104,    94,    95,    96,    97,    98,
      99,   100,   101,   102,   103,   104,    88,    -1,    90,    91,
      92,    -1,    94,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104,    88,    -1,    90,    91,    92,    -1,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
      -1,    -1,    -1,    -1,    88,    -1,    90,    91,    92,   114,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,    -1,    -1,    88,    -1,    90,    91,    92,   112,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
      -1,    -1,    88,    -1,    90,    91,    92,   112,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   103,   104,    88,
      -1,    90,    91,    92,   110,    94,    95,    96,    97,    98,
      99,   100,   101,   102,   103,   104,    88,    -1,    90,    91,
      92,   110,    94,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104,    88,    -1,    90,    91,    92,   110,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
      -1,    -1,    -1,   108,    88,    89,    90,    91,    92,    -1,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,    88,    -1,    90,    91,    92,    -1,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,    88,    -1,
      90,    91,    92,    -1,    94,    95,    96,    97,    98,    99,
     100,   101,   102,   103,   104,    90,    91,    92,    -1,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
      92,    -1,    94,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,   120,   121,     0,   124,    46,    47,    48,   122,   125,
     126,   129,   153,   157,    62,   128,    62,   130,   154,   155,
       6,     8,    56,   123,   158,   164,    89,   105,   127,    89,
     127,   127,    62,    62,    62,     6,     8,     1,    10,    12,
      14,    57,    59,    86,   231,   232,   233,   240,   242,   245,
     249,   252,     1,    25,    26,    62,    63,    76,    78,    85,
      93,   100,   101,   109,   179,   180,    49,    51,    52,    55,
      62,    75,    80,    81,   131,   132,   133,   136,   137,   138,
     147,   148,   149,   150,   180,    89,   108,   156,   159,   165,
      62,    62,    70,   235,   243,   241,   250,    61,   238,   246,
     127,   181,   182,   109,   187,   109,   109,   109,   180,   180,
     180,   180,   111,   118,    88,    90,    91,    92,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   103,   104,   134,
     142,   142,   109,   113,   115,   142,    40,   131,    62,   109,
     109,   162,   169,    63,   239,    62,   189,   190,    62,   227,
     228,   238,   180,    62,   231,   190,   190,    79,   110,   180,
     188,    62,   179,   179,   183,   110,   180,    62,   180,   180,
     180,   180,   180,   180,   180,   180,   180,   180,   180,   180,
     180,   180,   180,   106,   139,   111,    63,   180,    62,   133,
     149,   151,   152,   111,   180,   156,    48,   171,   172,   173,
     175,   171,   109,   109,   238,    41,    89,   105,    28,    89,
     191,    89,   108,   127,   191,   124,   178,    89,   191,   191,
     108,   110,   108,   110,    62,   112,    89,    62,   135,   140,
     131,   108,   114,   116,   117,   117,   180,   174,   110,   108,
     127,    62,   176,   110,   171,   171,   180,   237,   180,   131,
     190,   231,   180,   228,   228,   231,    36,   193,   194,   179,
     180,   180,    79,   180,   131,    89,   180,    62,   107,   108,
     143,   144,   145,   112,    63,   152,   152,   112,   176,   127,
     173,   173,    89,   108,   177,   166,   110,   110,    39,   234,
      35,     3,    13,   244,     3,    15,   226,     3,    58,   251,
      14,    16,    21,    24,    32,    34,    42,    43,    44,    45,
      62,    77,    82,    83,    84,   179,   195,   196,   197,   198,
     203,   205,   211,   214,   215,   216,   217,   218,   221,   222,
     223,   224,   229,   247,     3,    30,   185,     3,    31,   186,
     110,   179,    62,     3,    54,   127,   141,    62,    53,   110,
      53,   160,   131,    62,    89,   127,    89,   178,   180,   225,
     180,   180,   212,   180,   180,   230,   179,    61,   180,    61,
     180,   187,   179,   109,   109,   109,    41,   127,   191,   108,
     144,    89,   108,   146,   131,   131,   178,   177,   131,   131,
     193,    37,   192,   227,    17,   206,   190,   191,   238,   180,
     219,   179,    79,   180,   196,   231,   184,   131,    62,   161,
     127,   127,     3,    11,   236,   180,   191,   193,   207,   191,
     193,   108,    62,   108,     3,    87,   248,   180,   146,   193,
     167,   193,    18,    19,   200,   201,   202,   209,   193,     3,
      33,   204,   179,    89,   179,   110,     3,     7,   163,   178,
     226,   180,   193,     3,    20,   199,   200,    22,   202,   210,
       3,    29,   213,   110,   179,   110,   127,   168,    17,   188,
       3,    23,   208,   220,   193,   193,    89,   108,     3,     9,
     170,   193,   180,   127,   110
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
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



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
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
	    /* Fall through.  */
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

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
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
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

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
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:
#line 193 "mu.y"
    { symtab->pushscope(); }
    break;

  case 3:
#line 195 "mu.y"
    { theprog->globals = symtab->getscope(); }
    break;

  case 4:
#line 197 "mu.y"
    { theprog->procedures = symtab->getscope(); }
    break;

  case 5:
#line 199 "mu.y"
    {
			  /* normally, the popscope() changes the offset
			   * so we have to save and restore the offset we want. */
			  theprog->bits_in_world = offset;

			  theprog->rules = (yyvsp[(6) - (6)].rule_p);
			  Error.CondError( !hasrule,
					  "Program has no rules.");
			  Error.CondError( !has_startstate,
					  "Program has no startstates.");

			  symtab->popscope();
			  Error.CondError( symtab->topscope() != 0,
					  "Internal: Didn't pop enough scopes.");
			}
    break;

  case 14:
#line 245 "mu.y"
    {
			  decl *tconst = new constdecl((yyvsp[(3) - (3)].expr_p));
			  symtab->declare( (yyvsp[(1) - (3)].lex), tconst );
			}
    break;

  case 17:
#line 260 "mu.y"
    {
			  // declare new type
			  ste * s = symtab->declare((yyvsp[(1) - (3)].lex),(yyvsp[(3) - (3)].typedecl_p));
			  // Should this be declare_global?

			  // scalarset extension
  			  // if the new type is a scalarset, 
			  // reset id strings and put it into scalarsetlist
			  if ((yyvsp[(3) - (3)].typedecl_p)->gettypeclass() == typedecl::Scalarset)
			    {	
			      // reset id strings
 			      ((scalarsettypedecl *) (yyvsp[(3) - (3)].typedecl_p))->setupid((yyvsp[(1) - (3)].lex));

			      // put into scalarsetlist
 			      if (((scalarsettypedecl *)(yyvsp[(3) - (3)].typedecl_p))->getsize() > 1) 
				theprog->symmetry.add(s);
			    }
			}
    break;

  case 27:
#line 296 "mu.y"
    {
			  decl *t = (typedecl *)symtab->lookup((yyvsp[(1) - (1)].lex))->getvalue();
			  if ( Error.CondError( t->getclass() != decl::Type,
					 "%s is not a type name.",
					 (yyvsp[(1) - (1)].lex)->getname() ) )
			    (yyval.typedecl_p) = errortype;
			  else (yyval.typedecl_p) = (typedecl *) t;
			}
    break;

  case 28:
#line 309 "mu.y"
    {
			  enumdecl = new enumtypedecl( enumval, enumval);
			  shiftenum = enumval;
			}
    break;

  case 29:
#line 314 "mu.y"
    {
			  enumdecl->setright( enumval - 1 );
			  enumdecl->setidvalues( symtab->getscope() );
			  (yyval.typedecl_p) = enumdecl;
			}
    break;

  case 30:
#line 333 "mu.y"
    {
			  (yyval.ste_p) = symtab->declare((yyvsp[(3) - (3)].lex),
					       new constdecl(enumval++, /* -
							     shiftenum+1, */
							     enumdecl));
			}
    break;

  case 31:
#line 340 "mu.y"
    {
			  (yyval.ste_p) = symtab->declare((yyvsp[(2) - (2)].lex),
					       new constdecl(enumval++, /* -
							     shiftenum+1, */
							     enumdecl));
			  Error.Error("Murphi 2 requires elements of enums to be separated by commas.");
			}
    break;

  case 32:
#line 348 "mu.y"
    {
			  (yyval.ste_p) = symtab->declare((yyvsp[(1) - (1)].lex),
					       new constdecl(enumval++, /* -
							     shiftenum+1, */
							     enumdecl));
			}
    break;

  case 33:
#line 359 "mu.y"
    {
			  (yyval.typedecl_p) = new subrangetypedecl((yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 34:
#line 367 "mu.y"
    {
			  (yyval.typedecl_p) = new realtypedecl((yyvsp[(3) - (6)].integer), (yyvsp[(5) - (6)].integer));
			}
    break;

  case 35:
#line 375 "mu.y"
    {
			  /* we _can_ have record declarations within
			   * record declarations, so we _have_ to save
			   * and restore the list. */
			  (yyval.ste_p) = curfields;
			  curfields = NULL;
			}
    break;

  case 36:
#line 384 "mu.y"
    {
			  (yyval.integer) = offset;
			  offset = 0;
			}
    break;

  case 37:
#line 389 "mu.y"
    {
			  (yyval.typedecl_p) = new recordtypedecl((yyvsp[(2) - (6)].boolean),
						  curfields->reverse() );
			  curfields = (yyvsp[(3) - (6)].ste_p);
			  offset = (yyvsp[(4) - (6)].integer);
			}
    break;

  case 40:
#line 408 "mu.y"
    { (yyval.boolean) = FALSE; }
    break;

  case 41:
#line 414 "mu.y"
    {}
    break;

  case 42:
#line 420 "mu.y"
    {}
    break;

  case 43:
#line 422 "mu.y"
    {}
    break;

  case 44:
#line 428 "mu.y"
    {
			  (yyval.lexlist_p) = not_yet_declared;
			  not_yet_declared = NULL;
			}
    break;

  case 45:
#line 433 "mu.y"
    { 
			  for (lexlist *ll = new lexlist((yyvsp[(2) - (3)].lex), not_yet_declared);
			       ll != NULL;
			       ll = ll->next)
			    { /* 'hand-declare' the field. */
			      ste *tmpste = new ste( ll->l, 0, new vardecl((yyvsp[(3) - (3)].typedecl_p)) );
			      tmpste->next = curfields;
			      curfields = tmpste;
			    }
			  not_yet_declared = (yyvsp[(1) - (3)].lexlist_p);
			}
    break;

  case 46:
#line 450 "mu.y"
    {
			  not_yet_declared = new lexlist( (yyvsp[(2) - (3)].lex), not_yet_declared );
			  (yyval.typedecl_p) = (yyvsp[(3) - (3)].typedecl_p);
			}
    break;

  case 47:
#line 456 "mu.y"
    {
			  (yyval.typedecl_p) = (yyvsp[(2) - (2)].typedecl_p);

 			  // scalarset warning
 			  if ( (yyvsp[(2) - (2)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(2) - (2)].typedecl_p))->isnamed())
 			    Error.Warning("The anonymous scalarset type in the field of a record is useless.");
			}
    break;

  case 48:
#line 469 "mu.y"
    {
			  (yyval.typedecl_p) = new arraytypedecl((yyvsp[(2) - (7)].boolean),(yyvsp[(4) - (7)].typedecl_p),(yyvsp[(7) - (7)].typedecl_p));

			  // scalarset warning
			  if ( (yyvsp[(4) - (7)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(4) - (7)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type in the index of an array is useless.");
			  if ( (yyvsp[(7) - (7)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(7) - (7)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type as type of the elements of an array is useless.");
			}
    break;

  case 49:
#line 483 "mu.y"
    {
			  (yyval.typedecl_p) = new multisettypedecl((yyvsp[(2) - (7)].boolean),(yyvsp[(4) - (7)].expr_p),(yyvsp[(7) - (7)].typedecl_p));

			  // scalarset warning
			  if ( (yyvsp[(7) - (7)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(7) - (7)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type as type of the elements of an array is useless.");
			}
    break;

  case 50:
#line 494 "mu.y"
    {
			  (yyval.typedecl_p) = new scalarsettypedecl((yyvsp[(3) - (4)].expr_p), enumval);
			  enumval += (yyvsp[(3) - (4)].expr_p)->getvalue();
			}
    break;

  case 51:
#line 501 "mu.y"
    {
 			  (yyval.typedecl_p) = new uniontypedecl(unionmembers);
			  unionmembers = NULL;                      
			}
    break;

  case 54:
#line 513 "mu.y"
    {
			  // lookup id in symtable and check whether it is a typedecl
			  ste *s = symtab->lookup((yyvsp[(1) - (1)].lex));
			  Error.CondError( s->getvalue()->getclass() != decl::Type,
					 "%s is not a scalarset type name.",
					 (yyvsp[(1) - (1)].lex)->getname() );

			  // check whether it is a scalarsettypedecl
			  typedecl *t = (typedecl *) s->getvalue();
			  Error.CondError( ( t->gettypeclass() != typedecl::Scalarset
					     && t->gettypeclass() != typedecl::Enum ),
					 "%s is not a scalarset/enum type name.",
					 (yyvsp[(1) - (1)].lex)->getname() );

			  // check whether it has been used in this union before
			  for (stelist * elt = unionmembers; elt != NULL; elt=elt->next)
			    Error.CondError( ( elt->s->name != NULL && elt->s->name == (yyvsp[(1) - (1)].lex) ),
					    "%s is used more than once in a union.",
					    (yyvsp[(1) - (1)].lex)->getname() );

			  // enter into list
			  unionmembers = new stelist(s, unionmembers);
			}
    break;

  case 55:
#line 537 "mu.y"
    {
			  Error.Warning("The anonymous scalarset type in the union is useless.");
			}
    break;

  case 56:
#line 541 "mu.y"
    {
			  ste * s = new ste(NULL,0,(yyvsp[(1) - (1)].typedecl_p)); 

			  // enter into list
			  unionmembers = new stelist(s, unionmembers);
			}
    break;

  case 57:
#line 553 "mu.y"
    { ; }
    break;

  case 58:
#line 555 "mu.y"
    { ; }
    break;

  case 59:
#line 561 "mu.y"
    { 
			  (yyval.lexlist_p) = not_yet_declared;
			  not_yet_declared = NULL;
			}
    break;

  case 60:
#line 566 "mu.y"
    { 
			  for (lexlist *ll = new lexlist((yyvsp[(2) - (3)].lex), not_yet_declared);
			       ll != NULL;
			       ll = ll->next)
			    symtab->declare( ll->l,
					    new vardecl((yyvsp[(3) - (3)].typedecl_p)) );
			  not_yet_declared = (yyvsp[(1) - (3)].lexlist_p);
			}
    break;

  case 61:
#line 580 "mu.y"
    {
			  not_yet_declared = new lexlist((yyvsp[(2) - (3)].lex), not_yet_declared);
			  (yyval.typedecl_p) = (yyvsp[(3) - (3)].typedecl_p);
			}
    break;

  case 62:
#line 585 "mu.y"
    {
			  (yyval.typedecl_p) = (yyvsp[(2) - (2)].typedecl_p); 

			  // scalarset warning
			  if ( (yyvsp[(2) - (2)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(2) - (2)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type in variable declaration is useless.");
			}
    break;

  case 66:
#line 604 "mu.y"
    {
			  symtab->pushscope();
			}
    break;

  case 67:
#line 608 "mu.y"
    {
			  (yyval.decl_p) = new procdecl();
			  ((procdecl *) (yyval.decl_p))->params =
			    symtab->dupscope()->reverse();
			  symtab->pushscope();
			  returntype = voidtype;
			}
    break;

  case 68:
#line 616 "mu.y"
    {
			  symtab->declare_global((yyvsp[(2) - (9)].lex), (yyvsp[(8) - (9)].decl_p));
			}
    break;

  case 69:
#line 620 "mu.y"
    {
			  ste *decls = symtab->popscope();
			  symtab->popscope(); /* Clear parameters. */
			  procdecl *proc = (procdecl *) (yyvsp[(8) - (13)].decl_p);
			  proc->decls = decls;
			  proc->body = (yyvsp[(11) - (13)].stmt_p);
			}
    break;

  case 70:
#line 628 "mu.y"
    {
			  symtab->pushscope();
			}
    break;

  case 71:
#line 632 "mu.y"
    {
			  procdecl *proc = new procdecl();
			  proc->set_external_decl(TRUE);
			  proc->params = symtab->dupscope()->reverse();
			  proc->decls = NULL;
			  proc->body = NULL;
			  symtab->popscope(); /* Clear parameters. */
			  symtab->declare_global((yyvsp[(3) - (8)].lex), proc);
			}
    break;

  case 74:
#line 651 "mu.y"
    {
			  symtab->pushscope();
			}
    break;

  case 75:
#line 655 "mu.y"
    {
			  (yyval.integer) = localscope;
			}
    break;

  case 76:
#line 659 "mu.y"
    {
			  funcdecl * func = new funcdecl;
			  (yyval.decl_p) = func;
			  func->params = symtab->dupscope()->reverse();
			  if ((yyvsp[(9) - (10)].typedecl_p)->name == NULL)
			    symtab->declare_global(
						   ltable.enter(
								tsprintf("_type_%d",
									 new_int()
									 )
								),
						   (yyvsp[(9) - (10)].typedecl_p) );
			  func->returntype = (yyvsp[(9) - (10)].typedecl_p);
			  localscope = symtab->pushscope();

			  // scalarset warning
			  if ( (yyvsp[(9) - (10)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(9) - (10)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type as return type of a function is useless.");
			}
    break;

  case 77:
#line 679 "mu.y"
    {
			  symtab->declare_global((yyvsp[(2) - (12)].lex), (yyvsp[(11) - (12)].decl_p));
			  returntype = (yyvsp[(9) - (12)].typedecl_p);
			  (yyval.boolean) = hasreturn;
			  hasreturn = FALSE;
			  sideeffects = FALSE;
			}
    break;

  case 78:
#line 687 "mu.y"
    {
			  ste *decls = symtab->popscope();
			  symtab->popscope(); /* remove parameters. */
			  funcdecl *func = (funcdecl *) (yyvsp[(11) - (16)].decl_p);
			  func->decls = decls;
			  func->body = (yyvsp[(14) - (16)].stmt_p);
			  func->sideeffects = sideeffects;
			  Error.CondError( !hasreturn,
					  "function %s never returns a value.",
					  (yyvsp[(2) - (16)].lex)->getname() );
			  localscope = (yyvsp[(7) - (16)].integer);
			  hasreturn = (yyvsp[(13) - (16)].boolean);
			}
    break;

  case 79:
#line 701 "mu.y"
    {
			  symtab->pushscope();
			}
    break;

  case 80:
#line 705 "mu.y"
    {
			  funcdecl *func = new funcdecl;
			  func->set_external_decl(TRUE);
			  func->params = symtab->dupscope()->reverse();
			  if ((yyvsp[(9) - (10)].typedecl_p)->name == NULL)
			    symtab->declare_global(
						   ltable.enter(
								tsprintf("_type_%d",
									 new_int()
									 )
								),
						   (yyvsp[(9) - (10)].typedecl_p) );
			  func->returntype = (yyvsp[(9) - (10)].typedecl_p);
			  func->decls = NULL;
			  func->body = NULL;
			  func->sideeffects = TRUE;
			  symtab->popscope(); /* remove parameters. */
			  symtab->declare_global((yyvsp[(3) - (10)].lex), func);

			  // scalarset warning
			  if ( (yyvsp[(9) - (10)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(9) - (10)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type as return type of an extern function is useless.");
			}
    break;

  case 83:
#line 738 "mu.y"
    {}
    break;

  case 88:
#line 748 "mu.y"
    {
			  Error.Error("Murphi 2 requires formal parameters to be separated by semi-colons.");
			}
    break;

  case 89:
#line 759 "mu.y"
    {
			  paramclass = VAR;
			  (yyval.lexlist_p) = not_yet_declared;
			  not_yet_declared = NULL;
			}
    break;

  case 90:
#line 765 "mu.y"
    { not_yet_declared = (yyvsp[(2) - (3)].lexlist_p); }
    break;

  case 91:
#line 767 "mu.y"
    {
			  paramclass = CONST;
			  (yyval.lexlist_p) = not_yet_declared;
			  not_yet_declared = NULL;
			}
    break;

  case 92:
#line 773 "mu.y"
    { not_yet_declared = (yyvsp[(2) - (2)].lexlist_p); }
    break;

  case 93:
#line 778 "mu.y"
    {
			  for ( lexlist *ll = new lexlist((yyvsp[(1) - (2)].lex), not_yet_declared);
			       ll != NULL;
			       ll = ll->next )
			    {
			      param *p = NULL;
			      switch ( paramclass ) {
			      case VAR:
				p = new varparam((yyvsp[(2) - (2)].typedecl_p));
				break;
			      case CONST:
				p = new constparam((yyvsp[(2) - (2)].typedecl_p));
				break;
			      default:
				p = errorparam;
				break;
			      }
			      symtab->declare(ll->l, p);
			    }
			}
    break;

  case 94:
#line 803 "mu.y"
    {
			  not_yet_declared = new lexlist((yyvsp[(2) - (3)].lex), not_yet_declared);
			  (yyval.typedecl_p) = (yyvsp[(3) - (3)].typedecl_p);
			}
    break;

  case 95:
#line 809 "mu.y"
    {
			  (yyval.typedecl_p) = (yyvsp[(2) - (2)].typedecl_p);

			  // scalarset warning
			  if ( (yyvsp[(2) - (2)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(2) - (2)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type in formal is useless.");
			}
    break;

  case 98:
#line 829 "mu.y"
    {
			  ste *tmpste = symtab->lookup((yyvsp[(1) - (1)].lex));
			  Error.CondError( ( tmpste->getvalue()->getclass() == decl::Type || 
					     tmpste->getvalue()->getclass() == decl::Proc ),
					   "Non Variable found when variable is expected.");
			  (yyval.desig_p) = tmpste->getvalue()->getdesignator(tmpste);
			}
    break;

  case 99:
#line 838 "mu.y"
    { (yyval.desig_p) = new designator ( (yyvsp[(1) - (4)].desig_p), (yyvsp[(3) - (4)].expr_p) ); }
    break;

  case 100:
#line 841 "mu.y"
    { 
			  (yyval.desig_p) = new designator ( (yyvsp[(1) - (3)].desig_p), (yyvsp[(3) - (3)].lex) );
			}
    break;

  case 101:
#line 849 "mu.y"
    {
			  (yyval.expr_p) = new condexpr((yyvsp[(1) - (5)].expr_p),(yyvsp[(3) - (5)].expr_p),(yyvsp[(5) - (5)].expr_p));
			}
    break;

  case 102:
#line 853 "mu.y"
    {
			  (yyval.expr_p) = new boolexpr(IMPLIES, (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p)); }
    break;

  case 103:
#line 856 "mu.y"
    {
			  (yyval.expr_p) = new boolexpr('|', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 104:
#line 860 "mu.y"
    { 
			  (yyval.expr_p) = new boolexpr('&', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 105:
#line 864 "mu.y"
    {
			  (yyval.expr_p) = new notexpr((yyvsp[(2) - (2)].expr_p));
			}
    break;

  case 106:
#line 868 "mu.y"
    { 
			  (yyval.expr_p) = new compexpr('<', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 107:
#line 872 "mu.y"
    { 
			  (yyval.expr_p) = new compexpr(LEQ, (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 108:
#line 876 "mu.y"
    { 
			  (yyval.expr_p) = new compexpr('>', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 109:
#line 880 "mu.y"
    {
			  (yyval.expr_p) = new compexpr(GEQ, (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 110:
#line 884 "mu.y"
    {
			  (yyval.expr_p) = new equalexpr('=', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 111:
#line 888 "mu.y"
    { 
			  (yyval.expr_p) = new equalexpr(NEQ, (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 112:
#line 892 "mu.y"
    { 
			  (yyval.expr_p) = new arithexpr('+', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 113:
#line 896 "mu.y"
    { 
			  (yyval.expr_p) = new arithexpr('-', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 114:
#line 900 "mu.y"
    {
			  (yyval.expr_p) = new unexpr('+',(yyvsp[(2) - (2)].expr_p));
			}
    break;

  case 115:
#line 904 "mu.y"
    {
			  (yyval.expr_p) = new unexpr('-',(yyvsp[(2) - (2)].expr_p));
			}
    break;

  case 116:
#line 908 "mu.y"
    { 
			  (yyval.expr_p) = new mulexpr('*', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 117:
#line 912 "mu.y"
    { 
			  (yyval.expr_p) = new mulexpr('/', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 118:
#line 916 "mu.y"
    {
			  (yyval.expr_p) = new mulexpr('%', (yyvsp[(1) - (3)].expr_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 119:
#line 920 "mu.y"
    { 
			  (yyval.expr_p) = new expr( (yyvsp[(1) - (1)].integer), inttype );
			}
    break;

  case 120:
#line 924 "mu.y"
    { 
			  (yyval.expr_p) = (yyvsp[(1) - (1)].desig_p);
			}
    break;

  case 121:
#line 928 "mu.y"
    {
			  (yyval.expr_p) = new funccall ( symtab->lookup((yyvsp[(1) - (2)].lex)), (yyvsp[(2) - (2)].exprlist_p) );
			}
    break;

  case 122:
#line 932 "mu.y"
    { 
			  (yyval.expr_p) = new isundefined ( (yyvsp[(3) - (4)].desig_p) );
			}
    break;

  case 123:
#line 936 "mu.y"
    { 
			  (yyval.expr_p) = new ismember ( (yyvsp[(3) - (6)].desig_p) , (yyvsp[(5) - (6)].typedecl_p) );
			}
    break;

  case 124:
#line 940 "mu.y"
    { (yyval.expr_p) = (yyvsp[(2) - (3)].expr_p); }
    break;

  case 125:
#line 942 "mu.y"
    { symtab->pushscope(); }
    break;

  case 126:
#line 944 "mu.y"
    {
			  (yyval.expr_p) = new quantexpr( FORALL, symtab->popscope(), (yyvsp[(5) - (6)].expr_p) );
			}
    break;

  case 127:
#line 948 "mu.y"
    { symtab->pushscope(); }
    break;

  case 128:
#line 950 "mu.y"
    {
			  (yyval.expr_p) = new quantexpr( EXISTS, symtab->popscope(), (yyvsp[(5) - (6)].expr_p) );
			}
    break;

  case 129:
#line 954 "mu.y"
    {
			  (yyval.expr_p) = error_expr;
			  /* perform magic--I don't understand this well. */
			}
    break;

  case 130:
#line 959 "mu.y"
    { symtab->pushscope(); }
    break;

  case 131:
#line 961 "mu.y"
    {
			  Error.CondError( (yyvsp[(6) - (7)].desig_p)->gettype()->gettypeclass() != typedecl::MultiSet,
					   "Parameter for choose must be a multiset");
			  multisetidtypedecl *t = new multisetidtypedecl((yyvsp[(6) - (7)].desig_p));
			  decl *tvar = new quantdecl(t);
			  symtab->declare( (yyvsp[(4) - (7)].lex), tvar );
			}
    break;

  case 132:
#line 969 "mu.y"
    {
			  (yyval.expr_p) = new multisetcount( symtab->popscope(FALSE), (yyvsp[(6) - (10)].desig_p), (yyvsp[(9) - (10)].expr_p) );
			}
    break;

  case 137:
#line 987 "mu.y"
    { (yyval.exprlist_p) = (yyvsp[(2) - (3)].exprlist_p)->reverse(); }
    break;

  case 138:
#line 989 "mu.y"
    { (yyval.exprlist_p) = NULL; }
    break;

  case 139:
#line 996 "mu.y"
    { (yyval.exprlist_p) = new exprlist((yyvsp[(3) - (3)].expr_p), (yyvsp[(1) - (3)].exprlist_p)); }
    break;

  case 140:
#line 998 "mu.y"
    { (yyval.exprlist_p) = new exprlist((yyvsp[(1) - (1)].expr_p)); }
    break;

  case 141:
#line 1000 "mu.y"
    { (yyval.exprlist_p) = new exprlist(TRUE, (yyvsp[(1) - (3)].exprlist_p)); }
    break;

  case 142:
#line 1002 "mu.y"
    { (yyval.exprlist_p) = new exprlist(TRUE); }
    break;

  case 143:
#line 1012 "mu.y"
    {
			  quantdecl *q = new quantdecl( (yyvsp[(3) - (3)].typedecl_p) );
			  (yyval.ste_p) = symtab->declare( (yyvsp[(1) - (3)].lex), q );

			  // scalarset warning
			  if ( (yyvsp[(3) - (3)].typedecl_p)->gettypeclass() == typedecl::Scalarset && !( (scalarsettypedecl *) (yyvsp[(3) - (3)].typedecl_p))->isnamed())
			    Error.Warning("The anonymous scalarset type in a quantifier is useless.");
			}
    break;

  case 144:
#line 1021 "mu.y"
    {
			  quantdecl *q = new quantdecl( (yyvsp[(3) - (6)].expr_p), (yyvsp[(5) - (6)].expr_p), (yyvsp[(6) - (6)].integer));
			  (yyval.ste_p) = symtab->declare( (yyvsp[(1) - (6)].lex), q);
			}
    break;

  case 145:
#line 1030 "mu.y"
    {
			  ste *p = (yyvsp[(1) - (3)].ste_p);
			  ste *q = p->getnext()->search( p->getname() );
			  Error.CondError( q != NULL &&
					  (q->getvalue()->getclass() == decl::Quant ||
					   q->getvalue()->getclass() == decl::Alias),
					   "Ruleset declaration shadows enclosing Ruleset or Alias.");
			}
    break;

  case 146:
#line 1039 "mu.y"
    {
			  ste *p = (yyvsp[(1) - (1)].ste_p);
			  ste *q = p->getnext()->search( p->getname() );
			  Error.CondError( q != NULL &&
					  (q->getvalue()->getclass() == decl::Quant ||
					   q->getvalue()->getclass() == decl::Alias),
					   "Ruleset declaration shadows enclosing Ruleset or Alias.");
			}
    break;

  case 149:
#line 1058 "mu.y"
    { 
			  if (!Error.CondError (!(yyvsp[(2) - (2)].expr_p)->hasvalue(),
						"BY value must be constant."))
			    {
			      (yyval.integer) = (yyvsp[(2) - (2)].expr_p)->getvalue();
			      Error.CondError ( (yyval.integer) == 0,
					       "BY value must not be 0.");
			    }
			}
    break;

  case 150:
#line 1068 "mu.y"
    { (yyval.integer) = 1; }
    break;

  case 151:
#line 1076 "mu.y"
    { (yyval.stmt_p) = NULL; }
    break;

  case 152:
#line 1078 "mu.y"
    { (yyval.stmt_p) = (yyvsp[(2) - (2)].stmt_p); }
    break;

  case 153:
#line 1080 "mu.y"
    { (yyval.stmt_p) = NULL; }
    break;

  case 154:
#line 1086 "mu.y"
    { (yyvsp[(0) - (3)].stmt_p)->next = (yyvsp[(3) - (3)].stmt_p);
			  (yyvsp[(0) - (3)].stmt_p) = (yyvsp[(3) - (3)].stmt_p);
			  (yyval.stmt_p) = (yyvsp[(1) - (3)].stmt_p);
			}
    break;

  case 155:
#line 1091 "mu.y"
    { (yyval.stmt_p) = (yyvsp[(1) - (2)].stmt_p); }
    break;

  case 156:
#line 1093 "mu.y"
    {
			  (yyvsp[(0) - (1)].stmt_p) = (yyvsp[(1) - (1)].stmt_p);
			  (yyval.stmt_p) = (yyvsp[(1) - (1)].stmt_p);
			}
    break;

  case 172:
#line 1120 "mu.y"
    {
			  Error.CondWarning((yyvsp[(1) - (3)].desig_p)->getbase() != NULL && 
					    (yyvsp[(1) - (3)].desig_p)->getbase()->getscope() < localscope,
					    "Assignment makes function have side effects.");
			  (yyval.stmt_p) = new assignment ((yyvsp[(1) - (3)].desig_p), (yyvsp[(3) - (3)].expr_p));
			}
    break;

  case 173:
#line 1127 "mu.y"
    {
			  Error.CondWarning((yyvsp[(1) - (3)].desig_p)->getbase() != NULL &&
					    (yyvsp[(1) - (3)].desig_p)->getbase()->getscope() < localscope,
					    "Undefine makes function have side effects.");
			  (yyval.stmt_p) = new undefinestmt ( (yyvsp[(1) - (3)].desig_p) );
			}
    break;

  case 174:
#line 1141 "mu.y"
    { (yyval.stmt_p) = new ifstmt ((yyvsp[(2) - (6)].expr_p),(yyvsp[(4) - (6)].stmt_p), (yyvsp[(5) - (6)].stmt_p)); }
    break;

  case 177:
#line 1152 "mu.y"
    {
			  ((ifstmt *) (yyvsp[(1) - (2)].elsifs))->elsecode = (yyvsp[(2) - (2)].stmt_p);
			  (yyval.stmt_p) = (yyvsp[(1) - (2)].elsifs);
			}
    break;

  case 178:
#line 1157 "mu.y"
    { (yyval.stmt_p) = (yyvsp[(1) - (1)].stmt_p); }
    break;

  case 179:
#line 1164 "mu.y"
    { (yyval.elsifs) = new ifstmt ((yyvsp[(2) - (4)].expr_p), (yyvsp[(4) - (4)].stmt_p)); }
    break;

  case 180:
#line 1170 "mu.y"
    { (yyval.stmt_p) = (yyvsp[(2) - (2)].stmt_p); }
    break;

  case 181:
#line 1172 "mu.y"
    { (yyval.stmt_p) = NULL; }
    break;

  case 182:
#line 1180 "mu.y"
    { (yyval.stmt_p) = new whilestmt ( (yyvsp[(2) - (5)].expr_p), (yyvsp[(4) - (5)].stmt_p)); }
    break;

  case 185:
#line 1191 "mu.y"
    {
			  (yyval.typedecl_p) = switchtype;
			  switchtype = (yyvsp[(2) - (2)].expr_p)->gettype();
			  Error.CondError(!(yyvsp[(2) - (2)].expr_p)->gettype()->issimple(),
					  "Switch quantity must be of simple type.");
			}
    break;

  case 186:
#line 1197 "mu.y"
    { (yyval.cases) = NULL; }
    break;

  case 187:
#line 1201 "mu.y"
    {
			  (yyval.stmt_p) = new switchstmt ( (yyvsp[(2) - (7)].expr_p), (yyvsp[(5) - (7)].cases), (yyvsp[(6) - (7)].stmt_p));
			  switchtype = (yyvsp[(3) - (7)].typedecl_p);
			}
    break;

  case 190:
#line 1215 "mu.y"
    {
			  if ( (yyvsp[(0) - (2)].cases) != NULL )
			    {
			      (yyvsp[(0) - (2)].cases)->next = (yyvsp[(2) - (2)].cases);
			      (yyval.cases) = (yyvsp[(1) - (2)].cases);
			    }
			  else (yyval.cases) = (yyvsp[(2) - (2)].cases);
			  (yyvsp[(0) - (2)].cases) = (yyvsp[(2) - (2)].cases);
			}
    break;

  case 191:
#line 1225 "mu.y"
    { (yyval.cases) = NULL; }
    break;

  case 192:
#line 1231 "mu.y"
    { (yyval.cases) = new caselist ( (yyvsp[(2) - (4)].exprlist_p), (yyvsp[(4) - (4)].stmt_p)); }
    break;

  case 193:
#line 1237 "mu.y"
    { symtab->pushscope(); }
    break;

  case 194:
#line 1241 "mu.y"
    {
			  (yyval.stmt_p) = new forstmt (symtab->popscope(), (yyvsp[(5) - (6)].stmt_p));
			}
    break;

  case 197:
#line 1254 "mu.y"
    {
			  ste *proc = symtab->lookup((yyvsp[(1) - (2)].lex));
			  (yyval.stmt_p) = new proccall ( proc, (yyvsp[(2) - (2)].exprlist_p));
			}
    break;

  case 198:
#line 1263 "mu.y"
    {
			  Error.CondWarning((yyvsp[(2) - (2)].desig_p)->getbase() != NULL &&
					    (yyvsp[(2) - (2)].desig_p)->getbase()->getscope() < localscope,
					    "CLEAR makes function have side effects.");
			  (yyval.stmt_p) = new clearstmt ( (yyvsp[(2) - (2)].desig_p) );
			}
    break;

  case 199:
#line 1273 "mu.y"
    {
			  Error.CondWarning((yyvsp[(2) - (2)].desig_p)->getbase() != NULL &&
					    (yyvsp[(2) - (2)].desig_p)->getbase()->getscope() < localscope,
					    "Undefine makes function have side effects.");
			  (yyval.stmt_p) = new undefinestmt ( (yyvsp[(2) - (2)].desig_p) );
			}
    break;

  case 200:
#line 1283 "mu.y"
    {
			  (yyval.stmt_p) = new multisetaddstmt ( (yyvsp[(3) - (6)].desig_p), (yyvsp[(5) - (6)].desig_p) );
			}
    break;

  case 201:
#line 1290 "mu.y"
    { symtab->pushscope(); }
    break;

  case 202:
#line 1292 "mu.y"
    {
			  Error.CondError( (yyvsp[(6) - (6)].desig_p)->gettype()->gettypeclass() != typedecl::MultiSet,
					   "Parameter for choose must be a multiset");
			  multisetidtypedecl *t = new multisetidtypedecl((yyvsp[(6) - (6)].desig_p));
			  decl *tvar = new quantdecl(t);
			  symtab->declare( (yyvsp[(4) - (6)].lex), tvar );
			}
    break;

  case 203:
#line 1300 "mu.y"
    {
			  (yyval.stmt_p) = new multisetremovestmt( symtab->popscope(FALSE), (yyvsp[(6) - (10)].desig_p), (yyvsp[(9) - (10)].expr_p) );
			}
    break;

  case 204:
#line 1304 "mu.y"
    {
			  (yyval.stmt_p) = new multisetremovestmt ((yyvsp[(3) - (6)].expr_p),(yyvsp[(5) - (6)].desig_p));
			}
    break;

  case 205:
#line 1311 "mu.y"
    { (yyval.stmt_p) = new errorstmt ((yyvsp[(2) - (2)].string)); }
    break;

  case 206:
#line 1317 "mu.y"
    { (yyval.stmt_p) = new assertstmt ( (yyvsp[(2) - (3)].expr_p), (yyvsp[(3) - (3)].string) ); }
    break;

  case 207:
#line 1323 "mu.y"
    { (yyval.stmt_p) = new putstmt( (yyvsp[(2) - (2)].expr_p) ); }
    break;

  case 208:
#line 1325 "mu.y"
    { (yyval.stmt_p) = new putstmt( (yyvsp[(2) - (2)].string) ); }
    break;

  case 209:
#line 1331 "mu.y"
    {
			  symtab->pushscope();
			}
    break;

  case 210:
#line 1335 "mu.y"
    { (yyval.stmt_p) = new aliasstmt ( symtab->popscope(TRUE),
					      (yyvsp[(5) - (6)].stmt_p) ); }
    break;

  case 215:
#line 1352 "mu.y"
    {
			  Error.Error("Murphi 2 separates aliases with semicolons.");
			}
    break;

  case 216:
#line 1356 "mu.y"
    {}
    break;

  case 217:
#line 1362 "mu.y"
    {
			  aliasdecl *adcl = new aliasdecl ( (yyvsp[(3) - (3)].expr_p) );
			  (yyval.ste_p) = symtab->declare ( (yyvsp[(1) - (3)].lex), adcl );
			}
    break;

  case 218:
#line 1371 "mu.y"
    { 
			  if ( returntype == voidtype )
			    {
			      Error.CondError((yyvsp[(2) - (2)].expr_p) != NULL,
					      "Can't return a value from here.");
			    }
			  else
			    {
			      Error.CondError(!type_equal(returntype,
							  (yyvsp[(2) - (2)].expr_p)->gettype() ),
					      "Invalid type for return value.");
			      hasreturn = TRUE;
			    }
			  (yyval.stmt_p) = new returnstmt ( (yyvsp[(2) - (2)].expr_p) );
			}
    break;

  case 219:
#line 1391 "mu.y"
    { (yyval.expr_p) = (yyvsp[(1) - (1)].expr_p); }
    break;

  case 220:
#line 1393 "mu.y"
    { (yyval.expr_p) = NULL; }
    break;

  case 221:
#line 1400 "mu.y"
    {
			  (yyvsp[(1) - (3)].rule_p)->next = (yyvsp[(3) - (3)].rule_p);
			  (yyval.rule_p) = (yyvsp[(1) - (3)].rule_p);
			}
    break;

  case 222:
#line 1405 "mu.y"
    { (yyval.rule_p) = (yyvsp[(1) - (2)].rule_p); }
    break;

  case 223:
#line 1407 "mu.y"
    { (yyval.rule_p) = (yyvsp[(1) - (1)].rule_p); }
    break;

  case 229:
#line 1420 "mu.y"
    { /* perform magic--I don't understand this well. */ }
    break;

  case 231:
#line 1427 "mu.y"
    {
			  (yyval.ste_p) = symtab->topste();
			  symtab->pushscope();
			  returntype = voidtype;
			}
    break;

  case 232:
#line 1434 "mu.y"
    {
			  stmt *stmts = (yyvsp[(8) - (9)].stmt_p) != NULL ? (yyvsp[(8) - (9)].stmt_p) : nullstmt;
			  (yyval.rule_p) = new simplerule((yyvsp[(6) - (9)].ste_p),
					      (yyvsp[(5) - (9)].expr_p),
					      symtab->popscope(),
			 		      stmts, (yyvsp[(2) - (9)].boolean), (yyvsp[(3) - (9)].integer));
			  (yyval.rule_p)->set_name((yyvsp[(4) - (9)].string));
			  hasrule = TRUE;
			}
    break;

  case 233:
#line 1447 "mu.y"
    { (yyval.boolean) = TRUE; }
    break;

  case 234:
#line 1448 "mu.y"
    { (yyval.boolean) = FALSE; }
    break;

  case 237:
#line 1458 "mu.y"
    {
			  Error.CondError(!type_equal((yyvsp[(1) - (2)].expr_p)->gettype(),
						      booltype),
					  "Condition for rule must be a boolean expression.");
			  (yyval.expr_p) = (yyvsp[(1) - (2)].expr_p);
			}
    break;

  case 238:
#line 1465 "mu.y"
    { (yyval.expr_p) = true_expr; }
    break;

  case 239:
#line 1471 "mu.y"
    { (yyval.string) = (yyvsp[(1) - (1)].string); }
    break;

  case 240:
#line 1473 "mu.y"
    { (yyval.string) = NULL; }
    break;

  case 241:
#line 1484 "mu.y"
    { (yyval.integer) = (yyvsp[(1) - (1)].integer); }
    break;

  case 242:
#line 1486 "mu.y"
    { (yyval.integer) = 0; }
    break;

  case 243:
#line 1492 "mu.y"
    { symtab->pushscope(); }
    break;

  case 244:
#line 1494 "mu.y"
    { (yyval.rule_p) = new aliasrule( symtab->popscope(FALSE), (yyvsp[(5) - (6)].rule_p)); }
    break;

  case 245:
#line 1500 "mu.y"
    { symtab->pushscope(); }
    break;

  case 246:
#line 1503 "mu.y"
    { (yyval.rule_p) = new quantrule( symtab->popscope(FALSE), (yyvsp[(5) - (6)].rule_p) ); }
    break;

  case 249:
#line 1514 "mu.y"
    { symtab->pushscope(); }
    break;

  case 250:
#line 1516 "mu.y"
    {
			  Error.CondError( (yyvsp[(5) - (5)].desig_p)->gettype()->gettypeclass() != typedecl::MultiSet,
					   "Parameter for choose must be a multiset");
			  multisetidtypedecl *t = new multisetidtypedecl((yyvsp[(5) - (5)].desig_p));
			  decl *tvar = new choosedecl(t);
			  symtab->declare( (yyvsp[(3) - (5)].lex), tvar );
			}
    break;

  case 251:
#line 1524 "mu.y"
    {
			  (yyval.rule_p) = new chooserule( symtab->popscope(FALSE), (yyvsp[(5) - (9)].desig_p), (yyvsp[(8) - (9)].rule_p) );
			}
    break;

  case 254:
#line 1543 "mu.y"
    {
			  (yyval.ste_p) = symtab->topste();
			  symtab->pushscope();
			}
    break;

  case 255:
#line 1548 "mu.y"
    {
			  stmt *body = (yyvsp[(5) - (6)].stmt_p) != NULL ? (yyvsp[(5) - (6)].stmt_p) : nullstmt;
			  (yyval.rule_p) = new startstate((yyvsp[(2) - (6)].ste_p),
					      symtab->popscope(),
					      body);
			  (yyval.rule_p)->set_name((yyvsp[(3) - (6)].string));
			  has_startstate = TRUE;
			}
    break;

  case 258:
#line 1572 "mu.y"
    {
			  (yyval.rule_p) = new invariant(symtab->topste(), (yyvsp[(3) - (3)].expr_p));
			  (yyval.rule_p)->set_name((yyvsp[(2) - (3)].string));
			}
    break;


/* Line 1267 of yacc.c.  */
#line 3515 "y.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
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

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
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
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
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
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}



