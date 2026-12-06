%{
#include<stdio.h>
int w=0,c=0,l=0,seen=0,lastnl=1;
%}
%%
[^ \t\n]+ {w++;c+=yyleng;seen=1;lastnl=0;}
[ \t]+ {seen=1;lastnl=0;}
\n {l++;seen=1;lastnl=1;}
%%
int main()
{
    printf("Enter the text (Ctrl+D to finish):\n");
    yylex();
    if(seen&&!lastnl) l++;
    printf("Word count = %d\n",w);
    printf("Character count = %d\n",c);
    printf("Line count = %d\n",l);
    return 0;
}
int yywrap()
{
    return 1;
}