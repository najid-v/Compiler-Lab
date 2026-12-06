%{
#include <stdio.h>
#include <stdlib.h>
%}

%%
[0-9]+ {
    long long num = atoll(yytext);
    long long temp = num;
    long long rev = 0;

    while (temp > 0) {
        rev = rev * 10 + temp % 10;
        temp = temp / 10;
    }

    if (num == rev)
        printf("%lld is Palindrome\n", num);
    else
        printf("%lld is Not Palindrome\n", num);
}

[^0-9\n]+ {
    printf("Invalid input\n");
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