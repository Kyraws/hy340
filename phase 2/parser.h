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

#ifndef YY_YY_PARSER_H_INCLUDED
# define YY_YY_PARSER_H_INCLUDED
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
    IF = 258,                      /* IF  */
    ELSE = 259,                    /* ELSE  */
    WHILE = 260,                   /* WHILE  */
    FOR = 261,                     /* FOR  */
    FUNCTION = 262,                /* FUNCTION  */
    RETURN = 263,                  /* RETURN  */
    BREAK = 264,                   /* BREAK  */
    CONTINUE = 265,                /* CONTINUE  */
    AND = 266,                     /* AND  */
    NOT = 267,                     /* NOT  */
    OR = 268,                      /* OR  */
    LOCAL = 269,                   /* LOCAL  */
    TRUE = 270,                    /* TRUE  */
    FALSE = 271,                   /* FALSE  */
    NIL = 272,                     /* NIL  */
    ASSIGN = 273,                  /* ASSIGN  */
    PLUS = 274,                    /* PLUS  */
    MINUS = 275,                   /* MINUS  */
    MULTIPLY = 276,                /* MULTIPLY  */
    DIVIDE = 277,                  /* DIVIDE  */
    MODULO = 278,                  /* MODULO  */
    EQUALS = 279,                  /* EQUALS  */
    NOT_EQUALS = 280,              /* NOT_EQUALS  */
    PLUS_PLUS = 281,               /* PLUS_PLUS  */
    MINUS_MINUS = 282,             /* MINUS_MINUS  */
    GREATER_THAN = 283,            /* GREATER_THAN  */
    GREATER_EQUAL = 284,           /* GREATER_EQUAL  */
    LESS_THAN = 285,               /* LESS_THAN  */
    LESS_EQUAL = 286,              /* LESS_EQUAL  */
    INTEGER = 287,                 /* INTEGER  */
    REAL = 288,                    /* REAL  */
    ID = 289,                      /* ID  */
    STRING = 290,                  /* STRING  */
    SPACE = 291,                   /* SPACE  */
    NEWLINE = 292,                 /* NEWLINE  */
    LEFT_BRACE = 293,              /* LEFT_BRACE  */
    RIGHT_BRACE = 294,             /* RIGHT_BRACE  */
    LEFT_BRACKET = 295,            /* LEFT_BRACKET  */
    RIGHT_BRACKET = 296,           /* RIGHT_BRACKET  */
    LEFT_PARENTHESIS = 297,        /* LEFT_PARENTHESIS  */
    RIGHT_PARENTHESIS = 298,       /* RIGHT_PARENTHESIS  */
    SEMICOLON = 299,               /* SEMICOLON  */
    COMMA = 300,                   /* COMMA  */
    FULLSTOP = 301,                /* FULLSTOP  */
    COLON = 302,                   /* COLON  */
    DOUBLE_FULLSTOP = 303,         /* DOUBLE_FULLSTOP  */
    DOUBLE_COLON = 304,            /* DOUBLE_COLON  */
    UMINUS = 305,                  /* UMINUS  */
    BLOCK_COMMENT = 306,           /* BLOCK_COMMENT  */
    LINE_COMMENT = 307,            /* LINE_COMMENT  */
    UNKNOWN = 308                  /* UNKNOWN  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define IF 258
#define ELSE 259
#define WHILE 260
#define FOR 261
#define FUNCTION 262
#define RETURN 263
#define BREAK 264
#define CONTINUE 265
#define AND 266
#define NOT 267
#define OR 268
#define LOCAL 269
#define TRUE 270
#define FALSE 271
#define NIL 272
#define ASSIGN 273
#define PLUS 274
#define MINUS 275
#define MULTIPLY 276
#define DIVIDE 277
#define MODULO 278
#define EQUALS 279
#define NOT_EQUALS 280
#define PLUS_PLUS 281
#define MINUS_MINUS 282
#define GREATER_THAN 283
#define GREATER_EQUAL 284
#define LESS_THAN 285
#define LESS_EQUAL 286
#define INTEGER 287
#define REAL 288
#define ID 289
#define STRING 290
#define SPACE 291
#define NEWLINE 292
#define LEFT_BRACE 293
#define RIGHT_BRACE 294
#define LEFT_BRACKET 295
#define RIGHT_BRACKET 296
#define LEFT_PARENTHESIS 297
#define RIGHT_PARENTHESIS 298
#define SEMICOLON 299
#define COMMA 300
#define FULLSTOP 301
#define COLON 302
#define DOUBLE_FULLSTOP 303
#define DOUBLE_COLON 304
#define UMINUS 305
#define BLOCK_COMMENT 306
#define LINE_COMMENT 307
#define UNKNOWN 308

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 32 "parser.y"

	int intVal;
	float realVal;
	char* stringVal;
	struct SymTableEntry * symVal;

#line 180 "parser.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_H_INCLUDED  */
