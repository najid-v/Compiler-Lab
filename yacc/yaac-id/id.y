%{
#include <stdio.h>

int valid = 1;
int yylex(void);
void yyerror(const char *s);
%}

%token LETTER DIGIT

%%

S : LETTER L
  ;

L : LETTER L
  | DIGIT L
  |
  ;

%%

int main()
{
    printf("Enter any name of identifier: ");

    if (yyparse() == 0 && valid == 1)
    {
        printf("Identifier is valid...\n");
    }

    return 0;
}

void yyerror(const char *s)
{
    printf("The Identifier is not valid...\n");
    valid = 0;
}