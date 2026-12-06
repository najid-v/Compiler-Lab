%{
#include <stdio.h>
#include <stdlib.h>
%}

%%
[0-9]+ {
    long long num = atoll(yytext);
    int i, flag = 0;

    if (num <= 1) {
        flag = 1;
    }
    else {
        for (i = 2; i <= num / i; i++) {
            if (num % i == 0) {
                flag = 1;
                break;
            }
        }
    }

    if (flag == 0)
        printf("%lld is a Prime number\n", num);
    else
        printf("%lld is Not a Prime number\n", num);
}

[^0-9\n]+ {
    printf("Invalid input! Enter a number only.\n");
}

\n ;
%%

int yywrap()
{
    return 1;
}

int main()
{
    printf("Enter a number: ");
    yylex();
    return 0;
}