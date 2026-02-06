%{
#include "ast.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

Env* globalEnv = new Env(nullptr);

extern "C" int yylex();
void yyerror(const char *s);
%}

%union {
    int ival;
    bool bval;
    string* sval;
    Node* node;
    NodeVector* nodes;
    IdVector* ids;
    vector<Node*>* def_list;
}

%token <ival> NUMBER
%token <bval> BOOL_VAL
%token <sval> ID
%token PRINT_NUM PRINT_BOOL DEFINE FUN IF
%token PLUS MINUS MULTIPLY DIVIDE MOD GREATER SMALLER EQUAL
%token AND OR NOT
%token LPAREN RPAREN

%type <node> exp variable fun_exp fun_call if_exp num_op logical_op def_stmt stmt fun_body
%type <nodes> exps params
%type <ids> fun_ids id_list
%type <def_list> defs

%%

program:
    stmts
    ;

stmts:
    stmt stmts
    | stmt
    ;

stmt:
    exp { $1->eval(globalEnv); }
    | def_stmt { $1->eval(globalEnv); }
    | print_stmt
    ;

print_stmt:
    LPAREN PRINT_NUM exp RPAREN {
        Node* val = $3->eval(globalEnv);
        if (val->type != NODE_NUM) { cout << "Type error!" << endl; exit(1); }
        cout << val->getNum() << endl;
    }
    | LPAREN PRINT_BOOL exp RPAREN {
        Node* val = $3->eval(globalEnv);
        if (val->type != NODE_BOOL) { cout << "Type error!" << endl; exit(1); }
        cout << (val->getBool() ? "#t" : "#f") << endl;
    }
    ;

def_stmt:
    LPAREN DEFINE ID exp RPAREN {
        $$ = new DefNode(*$3, $4);
    }
    ;

exp:
    BOOL_VAL { $$ = new BoolNode($1); }
    | NUMBER { $$ = new NumNode($1); }
    | variable { $$ = $1; }
    | num_op { $$ = $1; }
    | logical_op { $$ = $1; }
    | fun_exp { $$ = $1; }
    | fun_call { $$ = $1; }
    | if_exp { $$ = $1; }
    ;

variable:
    ID { $$ = new IdNode(*$1); }
    ;

num_op:
    LPAREN PLUS exp exps RPAREN { 
        $4->insert($4->begin(), $3);
        $$ = new CallNode("+", *$4); 
    }
    | LPAREN MINUS exp exp RPAREN {
        NodeVector args = {$3, $4};
        $$ = new CallNode("-", args);
    }
    | LPAREN MULTIPLY exp exps RPAREN {
        $4->insert($4->begin(), $3);
        $$ = new CallNode("*", *$4); 
    }
    | LPAREN DIVIDE exp exp RPAREN {
        NodeVector args = {$3, $4};
        $$ = new CallNode("/", args);
    }
    | LPAREN MOD exp exp RPAREN {
        NodeVector args = {$3, $4};
        $$ = new CallNode("mod", args);
    }
    | LPAREN GREATER exp exp RPAREN {
        NodeVector args = {$3, $4};
        $$ = new CallNode(">", args);
    }
    | LPAREN SMALLER exp exp RPAREN {
        NodeVector args = {$3, $4};
        $$ = new CallNode("<", args);
    }
    | LPAREN EQUAL exp exps RPAREN {
        $4->insert($4->begin(), $3);
        $$ = new CallNode("=", *$4); 
    }
    ;

logical_op:
    LPAREN AND exp exps RPAREN {
        $4->insert($4->begin(), $3);
        $$ = new CallNode("and", *$4); 
    }
    | LPAREN OR exp exps RPAREN {
        $4->insert($4->begin(), $3);
        $$ = new CallNode("or", *$4); 
    }
    | LPAREN NOT exp RPAREN {
        NodeVector args = {$3};
        $$ = new CallNode("not", args);
    }
    ;

if_exp:
    LPAREN IF exp exp exp RPAREN {
        NodeVector args = {$3, $4, $5};
        $$ = new CallNode("if", args);
    }
    ;

fun_exp:
    LPAREN FUN fun_ids fun_body RPAREN {
        $$ = new FunNode(*$3, $4, globalEnv);
    }
    ;

fun_ids:
    LPAREN RPAREN { $$ = new IdVector(); }
    | LPAREN id_list RPAREN { $$ = $2; }
    ;

fun_body:
    defs exp {
        if ($1->empty()) {
            $$ = $2;
        } else {
            $$ = new BlockNode(*$1, $2);
        }
    }
    ;

defs:
    defs def_stmt {
        $1->push_back($2);
        $$ = $1;
    }
    | {
        $$ = new vector<Node*>();
    }
    ;

id_list:
    ID id_list { $2->insert($2->begin(), *$1); $$ = $2; }
    | ID { $$ = new IdVector(); $$->push_back(*$1); }
    ;

fun_call:
    LPAREN fun_exp params RPAREN {
        $$ = new CallNode($2, *$3); 
    }
    | LPAREN ID params RPAREN {
        $$ = new CallNode(*$2, *$3);
    }
    ;

params:
    exps { $$ = $1; }
    | { $$ = new NodeVector(); }
    ;

exps:
    exp exps { $2->insert($2->begin(), $1); $$ = $2; }
    | exp { $$ = new NodeVector(); $$->push_back($1); }
    ;

%%

void yyerror(const char *s) {
    cout << "syntax error" << endl;
    exit(1);
}

int main() {
    yyparse();
    return 0;
}