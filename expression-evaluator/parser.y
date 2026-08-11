%{
#include <stdio.h>
#include <stdlib.h>

#include "symtab.h"

int yylex(void);
void yyerror(const char *s);
extern int current_line_number;
extern int line_has_error;
%}

%union {
    double num;
    char *name;
}

%token <num> NUMBER
%token <name> IDENTIFIER

%type <num> expr term factor statement

%left '+' '-'
%left '*' '/'

%destructor { free($$); } IDENTIFIER

%%

input
    : statement '\n'
    ;

statement
    : IDENTIFIER '=' expr
      {
      if (!line_has_error) {
        assign($1, $3);
        printf("Variable %s assigned value %g\n", $1, $3);
      }
          free($1);
          $$ = $3;
      }
    | expr
      {
      if (!line_has_error) {
        printf("Result: %g\n", $1);
      }
          $$ = $1;
      }
    ;

expr
    : expr '+' term
      {
          $$ = $1 + $3;
      }
    | expr '-' term
      {
          $$ = $1 - $3;
      }
    | term
      {
          $$ = $1;
      }
    ;

term
    : term '*' factor
      {
          $$ = $1 * $3;
      }
    | term '/' factor
      {
          if ($3 == 0.0) {
              yyerror("division by zero");
              YYERROR;
          }
          $$ = $1 / $3;
      }
    | factor
      {
          $$ = $1;
      }
    ;

factor
    : '(' expr ')'
      {
          $$ = $2;
      }
    | NUMBER
      {
          $$ = $1;
      }
    | IDENTIFIER
      {
          $$ = lookup($1);
          free($1);
      }
    ;

%%

void yyerror(const char *s)
{
  line_has_error = 1;
  printf("Error: %s\n", s);
}
