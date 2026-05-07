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

#ifndef YY_YY_C_USERS_VADIM_DESKTOP_DD_TASK1_VARIANT18_INSPECT_SOURCE2AST_SOURCE2AST_41E8146CC0107AD31CF76932AFC772DAA74B4E0C_BUILD_PARSER_TAB_H_INCLUDED
# define YY_YY_C_USERS_VADIM_DESKTOP_DD_TASK1_VARIANT18_INSPECT_SOURCE2AST_SOURCE2AST_41E8146CC0107AD31CF76932AFC772DAA74B4E0C_BUILD_PARSER_TAB_H_INCLUDED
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
    IDENTIFIER = 258,              /* IDENTIFIER  */
    BOOL_LITERAL = 259,            /* BOOL_LITERAL  */
    STRING_LITERAL = 260,          /* STRING_LITERAL  */
    CHAR_LITERAL = 261,            /* CHAR_LITERAL  */
    HEX_LITERAL = 262,             /* HEX_LITERAL  */
    BITS_LITERAL = 263,            /* BITS_LITERAL  */
    DEC_LITERAL = 264,             /* DEC_LITERAL  */
    IF = 265,                      /* IF  */
    ELSE = 266,                    /* ELSE  */
    WHILE = 267,                   /* WHILE  */
    DO = 268,                      /* DO  */
    BREAK = 269,                   /* BREAK  */
    RETURN = 270,                  /* RETURN  */
    EXTERN = 271,                  /* EXTERN  */
    CLASS = 272,                   /* CLASS  */
    PUBLIC = 273,                  /* PUBLIC  */
    PRIVATE = 274,                 /* PRIVATE  */
    BUILTIN_TYPE = 275,            /* BUILTIN_TYPE  */
    PLUS = 276,                    /* PLUS  */
    MINUS = 277,                   /* MINUS  */
    STAR = 278,                    /* STAR  */
    SLASH = 279,                   /* SLASH  */
    PERCENT = 280,                 /* PERCENT  */
    LT = 281,                      /* LT  */
    GT = 282,                      /* GT  */
    LE = 283,                      /* LE  */
    GE = 284,                      /* GE  */
    EQEQ = 285,                    /* EQEQ  */
    NEQ = 286,                     /* NEQ  */
    LBRACE = 287,                  /* LBRACE  */
    RBRACE = 288,                  /* RBRACE  */
    LPAREN = 289,                  /* LPAREN  */
    RPAREN = 290,                  /* RPAREN  */
    SEMICOLON = 291,               /* SEMICOLON  */
    COMMA = 292,                   /* COMMA  */
    LBRACKET = 293,                /* LBRACKET  */
    RBRACKET = 294,                /* RBRACKET  */
    ASSIGN = 295,                  /* ASSIGN  */
    PLUS_ASSIGN = 296,             /* PLUS_ASSIGN  */
    MINUS_ASSIGN = 297,            /* MINUS_ASSIGN  */
    STAR_ASSIGN = 298,             /* STAR_ASSIGN  */
    SLASH_ASSIGN = 299,            /* SLASH_ASSIGN  */
    PERCENT_ASSIGN = 300,          /* PERCENT_ASSIGN  */
    COLON = 301,                   /* COLON  */
    DOT = 302,                     /* DOT  */
    NEW = 303,                     /* NEW  */
    AMPERSAND = 304,               /* AMPERSAND  */
    UPLUS = 305,                   /* UPLUS  */
    UMINUS = 306                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 12 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/src/parser/parser.y"

    char* str;
    ASTNode* node;

#line 120 "C:/Users/vadim/Desktop/dd/task1_variant18/_inspect_source2ast/source2ast-41e8146cc0107ad31cf76932afc772daa74b4e0c/build/parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_C_USERS_VADIM_DESKTOP_DD_TASK1_VARIANT18_INSPECT_SOURCE2AST_SOURCE2AST_41E8146CC0107AD31CF76932AFC772DAA74B4E0C_BUILD_PARSER_TAB_H_INCLUDED  */
