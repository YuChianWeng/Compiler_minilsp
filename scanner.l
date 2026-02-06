%{
#include "ast.h"
#include "parser.tab.h"
#include <string>

extern "C" int yylex();

using namespace std;
%}

SEPARATOR   [\t\n\r ]
LETTER      [a-z]
DIGIT       [0-9]

%%

{SEPARATOR}+    {}

"print-num"     { return PRINT_NUM; }
"print-bool"    { return PRINT_BOOL; }
"define"        { return DEFINE; }
"fun"           { return FUN; }
"if"            { return IF; }
"mod"           { return MOD; }
"and"           { return AND; }
"or"            { return OR; }
"not"           { return NOT; }

"#t"            { yylval.bval = true; return BOOL_VAL; }
"#f"            { yylval.bval = false; return BOOL_VAL; }

0|[1-9]{DIGIT}*|-[1-9]{DIGIT}* { 
    yylval.ival = stoi(yytext); 
    return NUMBER; 
}

"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MULTIPLY; }
"/"             { return DIVIDE; }
">"             { return GREATER; }
"<"             { return SMALLER; }
"="             { return EQUAL; }

"("             { return LPAREN; }
")"             { return RPAREN; }

{LETTER}({LETTER}|{DIGIT}|"-")* { 
    yylval.sval = new string(yytext); 
    return ID; 
}

.               { return yytext[0]; }

%%

int yywrap() { return 1; }