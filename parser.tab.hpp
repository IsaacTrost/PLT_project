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

#ifndef YY_YY_PARSER_TAB_HPP_INCLUDED
# define YY_YY_PARSER_TAB_HPP_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 1 "parser.y"

    #include "astnode.hpp"

#line 53 "parser.tab.hpp"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    FLOAT_LITERAL = 258,           /* FLOAT_LITERAL  */
    INTEGER_LITERAL = 259,         /* INTEGER_LITERAL  */
    BOOL_LITERAL = 260,            /* BOOL_LITERAL  */
    IDENTIFIER = 261,              /* IDENTIFIER  */
    FUNC_KEYWORD = 262,            /* FUNC_KEYWORD  */
    VAR_KEYWORD = 263,             /* VAR_KEYWORD  */
    LET_KEYWORD = 264,             /* LET_KEYWORD  */
    IF_KEYWORD = 265,              /* IF_KEYWORD  */
    ELSE_KEYWORD = 266,            /* ELSE_KEYWORD  */
    WHILE_KEYWORD = 267,           /* WHILE_KEYWORD  */
    PRINT_KEYWORD = 268,           /* PRINT_KEYWORD  */
    RETURN_KEYWORD = 269,          /* RETURN_KEYWORD  */
    INT_KEYWORD = 270,             /* INT_KEYWORD  */
    FLOAT_KEYWORD = 271,           /* FLOAT_KEYWORD  */
    BOOL_KEYWORD = 272,            /* BOOL_KEYWORD  */
    ASSIGN_OP = 273,               /* ASSIGN_OP  */
    EQUAL_OP = 274,                /* EQUAL_OP  */
    NEQ_OP = 275,                  /* NEQ_OP  */
    LT_OP = 276,                   /* LT_OP  */
    GT_OP = 277,                   /* GT_OP  */
    LEQ_OP = 278,                  /* LEQ_OP  */
    GEQ_OP = 279,                  /* GEQ_OP  */
    PLUS_OP = 280,                 /* PLUS_OP  */
    MINUS_OP = 281,                /* MINUS_OP  */
    MULTIPLY_OP = 282,             /* MULTIPLY_OP  */
    DIVIDE_OP = 283,               /* DIVIDE_OP  */
    LPAREN_DELIMITER = 284,        /* LPAREN_DELIMITER  */
    RPAREN_DELIMITER = 285,        /* RPAREN_DELIMITER  */
    LBRACE_DELIMITER = 286,        /* LBRACE_DELIMITER  */
    RBRACE_DELIMITER = 287,        /* RBRACE_DELIMITER  */
    SEMI_DELIMITER = 288,          /* SEMI_DELIMITER  */
    COMMA_DELIMITER = 289,         /* COMMA_DELIMITER  */
    COLON_DELIMITER = 290,         /* COLON_DELIMITER  */
    END_OF_FILE = 291,             /* END_OF_FILE  */
    UMINUS = 292                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 18 "parser.y"

    // Modify or add more types as needed
    ProgramNode* program;
    CodeItemNode* code_item;
    DeclNode* decl;
   
    std::vector<CodeItemNode*>* code_item_list;
    std::vector<DeclNode*>* decl_list;
    std::vector<ExprNode*>* expr_list;

    ParamNode* param;
    std::vector<ParamNode*>* param_list;

    FunDecNode* function_dec;
    VarDecNode* variable_dec;
    LetDecNode* let_dec;
    ExprNode* expr;
    LiteralExprNode* literal_expr;
    BinaryExprNode* binary_expr;
    UnaryExprNode* unary_expr;
    IdentifierExprNode* identifier_expr;
    FunctionCallExprNode* function_call_expr;
    StatementNode* statement;
    PrintStmtNode* print_stmt;
    AssignmentStmtNode* assignment_stmt;
    IfStmtNode* if_stmt;
    WhileStmtNode* while_stmt;
    ReturnStmtNode* return_stmt;

    DataType type;

    
    std::string* text;
    int intval;
    double floatval;
    bool boolval;

#line 145 "parser.tab.hpp"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined YYLTYPE && ! defined YYLTYPE_IS_DECLARED
typedef struct YYLTYPE YYLTYPE;
struct YYLTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define YYLTYPE_IS_DECLARED 1
# define YYLTYPE_IS_TRIVIAL 1
#endif


extern YYSTYPE yylval;
extern YYLTYPE yylloc;

int yyparse (ASTNode** root);


#endif /* !YY_YY_PARSER_TAB_HPP_INCLUDED  */
