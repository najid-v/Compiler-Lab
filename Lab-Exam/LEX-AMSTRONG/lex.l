%{
#include <stdio.h>
#include <string.h>
%}

%%
[0-9]+ {
    int n = 0, sum = 0, digit, len = strlen(yytext);
    int i;

    for (i = 0; i < len; i++)
        n = n * 10 + (yytext[i] - '0');

    int temp = n;

    while (temp > 0) {
        digit = temp % 10;
        int p = 1;

        for (i = 0; i < len; i++)
            p *= digit;

        sum += p;
        temp /= 10;
    }

    if (sum == n)
        printf("Armstrong Number\n");
    else
        printf("Not an Armstrong Number\n");
}

[^0-9\n]+ printf("Invalid input\n");
\n ;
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