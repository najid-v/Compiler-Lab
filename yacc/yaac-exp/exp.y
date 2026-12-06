%{
#include <stdio.h>

int yylex(void);
int yyerror(const char *s);
%}

%token NUMBER

%left '+' '-'
%left '*' '/'

%%

A : E
    {
        printf("Valid expression\n");
    }
    ;

E : E '+' E
  | E '-' E
  | E '*' E
  | E '/' E
  | '(' E ')'
  | NUMBER
  ;

%%

int main()
{
    printf("Enter any arithmetic operation: ");

    yyparse();

    return 0;
}

int yyerror(const char *s)
{
    printf("Invalid expression\n");
    return 0;
}