%code requires {
    #include "astnode.hpp"
} 
%{
#include <vector>
#include <string>
#include "astnode.hpp"
#include "exception.hpp"

#define YYDEBUG 1

void yyerror(ASTNode** root, const char* s);
extern int yylex();
%}
%parse-param { ASTNode** root }
%locations

%union {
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
}

// If you make changes here, remember to update the corresponding parts in lex file as well
%token <floatval> FLOAT_LITERAL
%token <intval> INTEGER_LITERAL 
%token <boolval> BOOL_LITERAL
%token <text> IDENTIFIER
%token FUNC_KEYWORD VAR_KEYWORD LET_KEYWORD IF_KEYWORD ELSE_KEYWORD WHILE_KEYWORD PRINT_KEYWORD RETURN_KEYWORD INT_KEYWORD FLOAT_KEYWORD BOOL_KEYWORD
%token ASSIGN_OP EQUAL_OP NEQ_OP LT_OP GT_OP LEQ_OP GEQ_OP
%token PLUS_OP MINUS_OP MULTIPLY_OP DIVIDE_OP
%token LPAREN_DELIMITER RPAREN_DELIMITER LBRACE_DELIMITER RBRACE_DELIMITER SEMI_DELIMITER COMMA_DELIMITER COLON_DELIMITER
%token END_OF_FILE

// Operator precedence and associativity (from lowest to highest precedence)
%left EQUAL_OP NEQ_OP
%left LT_OP GT_OP LEQ_OP GEQ_OP
%left PLUS_OP MINUS_OP
%left MULTIPLY_OP DIVIDE_OP
%precedence UMINUS

// Modify or add more %type declarations as needed
%type <program> program
%type <code_item> code_item
%type <decl> decl
%type <decl_list> decl_list
%type <code_item_list> code_item_list
%type <function_dec> function_dec
%type <code_item_list> block
%type <decl> declaration
%type <variable_dec> variable_dec
%type <expr> expr
%type <literal_expr> literal
%type <binary_expr> binary_expr
%type <unary_expr> unary_expr
%type <identifier_expr> identifier_expr
%type <function_call_expr> function_call_expr
%type <param_list> param_list
%type <param> param
%type <expr_list> expr_list
%type <statement> statement
%type <print_stmt> print_stmt
%type <assignment_stmt> assignment_stmt
%type <if_stmt> if_stmt
%type <while_stmt> while_stmt
%type <return_stmt> return_stmt
%type <type> type

%start program

%%
// Modify or add other grammar rules here...
program
    : decl_list END_OF_FILE {
        ProgramNode* ast = new ProgramNode();
        for (auto& decl : *$1)
            ast->addDecl(decl);
        *root = ast;
        $$ = ast;
    }
    ;
decl_list
    : decl_list decl {
        $$ = $1;
        $$->push_back($2);
    }
    | decl {
        $$ = new std::vector<DeclNode*>;
        $$->push_back($1);
    }
    ;
decl
    : function_dec {
        $$ = $1;
    }
    | variable_dec {
        $$ = $1;
    }
    ;

type : INT_KEYWORD {
    $$ = DataType::INT;
} | FLOAT_KEYWORD {
    $$ = DataType::FLOAT;
} | BOOL_KEYWORD {
    $$ = DataType::BOOL;
} ;

function_dec
    : FUNC_KEYWORD IDENTIFIER LPAREN_DELIMITER param_list RPAREN_DELIMITER COLON_DELIMITER type block {
        $$ = new FunDecNode();
        $$->name = $2;
        $$->param_list = $4;
        $$->type = $7;
        $$->code = $8;
    }
    ;
block
    : LBRACE_DELIMITER code_item_list RBRACE_DELIMITER {
        $$ = $2;
    }
    ;
code_item_list
    :  %empty {
        $$ = new std::vector<CodeItemNode*>();
    }//empty block
    | code_item_list code_item {
        $$ = $1;
        $$->push_back($2);
    }
    ;
code_item
    : statement {
        $$ = $1;
    }
    | declaration {
        $$ = $1;
    }
    ;

param_list
    : %empty {
        $$ = new std::vector<ParamNode*>();
    }
    | param_list COMMA_DELIMITER param {
        $$ = $1;
        $$->push_back($3);
    }
    | param {
        $$ = new std::vector<ParamNode*>();
        $$->push_back($1);
    }
    ;

param
    : IDENTIFIER COLON_DELIMITER type {
        $$ = new ParamNode();
        $$->name = $1;
        $$->type = $3;
    }
    ;

declaration
    : variable_dec {
        $$ = $1;
    }
    | function_dec {
        $$ = $1;
    }
    ;

variable_dec
    : VAR_KEYWORD IDENTIFIER COLON_DELIMITER type ASSIGN_OP expr SEMI_DELIMITER {
        $$ = new VarDecNode();
        $$->name = $2;
        $$->type = $4;
        $$->expr = $6;
    }
    | LET_KEYWORD IDENTIFIER COLON_DELIMITER type ASSIGN_OP expr SEMI_DELIMITER {
        $$ = new LetDecNode();
        $$->name = $2;
        $$->type = $4;
        $$->expr = $6;
    }
    ;
expr
    : literal {
        $$ = $1;
    }
    | binary_expr {
        $$ = $1;
    }
    | unary_expr {
        $$ = $1;
    }
    | identifier_expr {
        $$ = $1;
    }
    | function_call_expr {
        $$ = $1;
    }
    | LPAREN_DELIMITER expr RPAREN_DELIMITER {
        $$ = $2;  // Just return the inner expression, parentheses are for precedence
    } 
    ;
literal
    : FLOAT_LITERAL {
        $$ = new LiteralExprNode();
        $$->value.f = $1;
        $$->type = DataType::FLOAT;
    }
    | INTEGER_LITERAL {
        $$ = new LiteralExprNode();
        $$->value.i = $1;
        $$->type = DataType::INT;
    }
    | BOOL_LITERAL {
        $$ = new LiteralExprNode();
        $$->value.b = $1;
        $$->type = DataType::BOOL;
    }
    ;
binary_expr
    : expr PLUS_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("+");
    }
    | expr MINUS_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("-");
    }
    | expr MULTIPLY_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("*");
    }
    | expr DIVIDE_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("/");
    }
    | expr LT_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("<");
    }
    | expr GT_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string(">");
    }
    | expr LEQ_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("<=");
    }
    | expr GEQ_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string(">=");
    }
    | expr EQUAL_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("==");
    }
    | expr NEQ_OP expr {
        $$ = new BinaryExprNode();
        $$->left = $1;
        $$->right = $3;
        $$->op = new std::string("!=");
    }
    ;
unary_expr
    : MINUS_OP expr %prec UMINUS {
        $$ = new UnaryExprNode();
        $$->expr = $2;
        $$->op = new std::string("-");
    }
    ;

identifier_expr 
    : IDENTIFIER {
        $$ = new IdentifierExprNode();
        $$->name = $1;
    }
    ;
function_call_expr
    : IDENTIFIER LPAREN_DELIMITER expr_list RPAREN_DELIMITER {
        $$ = new FunctionCallExprNode();
        $$->name = $1;
        $$->args = $3;
    }
    ;

expr_list
    : expr_list COMMA_DELIMITER expr {
        $$ = $1;
        $$->push_back($3);
    }
    | expr {
        $$ = new std::vector<ExprNode*>();
        $$->push_back($1);
    }
    | %empty {
        $$ = new std::vector<ExprNode*>();
    }
    ;

statement
    : print_stmt {
        $$ = $1;
    }
    | assignment_stmt {
        $$ = $1;
    }
    | if_stmt {
        $$ = $1;
    }
    | while_stmt {
        $$ = $1;
    }
    | return_stmt {
        $$ = $1;
    }
    ;
print_stmt
    : PRINT_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER SEMI_DELIMITER {
        $$ = new PrintStmtNode();
        $$->expr = $3;
    }
    ;
assignment_stmt
    : IDENTIFIER ASSIGN_OP expr SEMI_DELIMITER {
        $$ = new AssignmentStmtNode();
        $$->name = $1;
        $$->expr = $3;
    }
    ;
if_stmt
    : IF_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER block {
        $$ = new IfStmtNode();
        $$->condition = $3;
        $$->then_block = $5;
        $$->else_block = nullptr;
    }
    | IF_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER block ELSE_KEYWORD block {
        $$ = new IfStmtNode();
        $$->condition = $3;
        $$->then_block = $5;
        $$->else_block = $7;
    }
    ;
while_stmt
    : WHILE_KEYWORD LPAREN_DELIMITER expr RPAREN_DELIMITER block {
        $$ = new WhileStmtNode();
        $$->condition = $3;
        $$->block = $5;
    }
    ;
return_stmt
    : RETURN_KEYWORD expr SEMI_DELIMITER {
        $$ = new ReturnStmtNode();
        $$->expr = $2;
    }
    ;
%%

void yyerror(ASTNode** root, const char* s) {
    (void)root;
    (void)s;
    throw ParserException(yylloc.first_line, yylloc.first_column);
}
