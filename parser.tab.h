/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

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

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     NUMBER = 258,
     BOOL_VAL = 259,
     ID = 260,
     PRINT_NUM = 261,
     PRINT_BOOL = 262,
     DEFINE = 263,
     FUN = 264,
     IF = 265,
     PLUS = 266,
     MINUS = 267,
     MULTIPLY = 268,
     DIVIDE = 269,
     MOD = 270,
     GREATER = 271,
     SMALLER = 272,
     EQUAL = 273,
     AND = 274,
     OR = 275,
     NOT = 276,
     LPAREN = 277,
     RPAREN = 278
   };
#endif
/* Tokens.  */
#define NUMBER 258
#define BOOL_VAL 259
#define ID 260
#define PRINT_NUM 261
#define PRINT_BOOL 262
#define DEFINE 263
#define FUN 264
#define IF 265
#define PLUS 266
#define MINUS 267
#define MULTIPLY 268
#define DIVIDE 269
#define MOD 270
#define GREATER 271
#define SMALLER 272
#define EQUAL 273
#define AND 274
#define OR 275
#define NOT 276
#define LPAREN 277
#define RPAREN 278




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 15 "parser.y"
{
    int ival;
    bool bval;
    string* sval;
    Node* node;
    NodeVector* nodes;
    IdVector* ids;
    vector<Node*>* def_list;
}
/* Line 1529 of yacc.c.  */
#line 105 "parser.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

