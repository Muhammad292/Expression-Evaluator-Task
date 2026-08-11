%option noyywrap
%option yylineno
%option noinput nounput

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.tab.h"

extern int current_line_number;
extern int line_has_error;
extern void yyerror(const char *s);

static void report_lexer_error(const char *message)
{
    yyerror(message);
}
%}

%%
[0-9]+(\.[0-9]+)?    { yylval.num = strtod(yytext, NULL); return NUMBER; }

[a-zA-Z_][a-zA-Z0-9_]*    {
        yylval.name = strdup(yytext);
        if (yylval.name == NULL) {
            report_lexer_error("out of memory");
            exit(EXIT_FAILURE);
        }
        return IDENTIFIER;
    }

[+\-*/()=]    { return yytext[0]; }

\n    { return '\n'; }

[ \t]+    { }

.    {
        char message[128];
        snprintf(message, sizeof(message), "invalid character '%c' at line %d", yytext[0], current_line_number);
        line_has_error = 1;
        report_lexer_error(message);
    }

%%
