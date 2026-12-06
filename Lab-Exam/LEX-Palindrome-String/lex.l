%{
#include <stdio.h>
#include <string.h>
%}

%%
[a-zA-Z0-9]+ {
    int i, len = strlen(yytext), flag = 1;

    for (i = 0; i < len / 2; i++) {
        if (yytext[i] != yytext[len - i - 1]) {
            flag = 0;
            break;
        }
    }

    if (flag)
        printf("Palindrome\n");
    else
        printf("Not Palindrome\n");
}

\n ;
.   printf("Invalid input\n");

%%

int main()
{
    printf("Enter a string: ");
    yylex();
    return 0;
}

int yywrap()
{
    return 1;
}