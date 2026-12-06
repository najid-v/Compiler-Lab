%{
#include <stdio.h>

int yylex(void);
void yyerror(const char *s);
%}

%token NUMBER
%left '+' '-'
%left '*' '/'

%%

A : E
    {
        printf("Result = %d\n", $1);
    }
    ;

E : E '+' E { $$ = $1 + $3; }
  | E '-' E { $$ = $1 - $3; }
  | E '*' E { $$ = $1 * $3; }
  | E '/' E
    {
        if ($3 == 0)
        {
            printf("Division by zero is not allowed\n");
            YYERROR;
        }
        else
            $$ = $1 / $3;
    }
  | '(' E ')' { $$ = $2; }
  | NUMBER { $$ = $1; }
  ;

%%

int main()
{
    printf("Enter any arithmetic expression with operators +, -, * and /:\n");

    if (yyparse() == 0)
    {
        printf("Expression is valid\n");
    }

    return 0;
}

void yyerror(const char *s)
{
    printf("Expression is invalid\n");
}