%{
#include<stdio.h>
int v=0,c=0;
%}
%%
[aeiouAEIOU] {v++;}
[a-zA-Z] {c++;}
\n {return 0;}
. ;
%%
int main()
{
    printf("Enter the word: ");
    yylex();
    printf("Vowel count = %d\n",v);
    printf("Consonants count = %d\n",c);
    return 0;
}
int yywrap()
{
    return 1;
}