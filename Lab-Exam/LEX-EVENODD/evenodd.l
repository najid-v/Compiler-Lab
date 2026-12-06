%{
#include <stdio.h>
#include <stdlib.h>
%}

%%
-?[0-9]+ {
    if (atoi(yytext) % 2 == 0)
        printf("Even\n");
    else
        printf("Odd\n");
}

[^ \t\n]+  printf("Invalid input\n");
[ \t\n]    ;
%%

int main()
{
    printf("Enter a number: ");
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}