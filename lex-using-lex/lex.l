%{
#include<stdio.h>
extern FILE *yyin;
%}
%%
"int"|"float"|"char"|"include"|"stdio"|"if"|"else"|"while"|"for"|"return"|"void"|"main" {printf("%-20s | %s\n","KEYWORD",yytext);}
[0-9]+ {printf("%-20s | %s\n","NUMBER",yytext);}
[a-zA-Z_][a-zA-Z0-9_]* {printf("%-20s | %s\n","IDENTIFIER",yytext);}
"=="|"+"|"-"|"*"|"/"|"%"|"=" {printf("%-20s | %s\n","OPERATOR",yytext);}
"#"|"<"|">"|"."|"("|")"|"{"|"}"|";"|"," {printf("%-20s | %s\n","SPECIAL CHARACTER",yytext);}
[ \t\n\r]+ ;
. {printf("%-20s | %s\n","SPECIAL CHARACTER",yytext);}
%%
int main()
{
    yyin=fopen("input.c","r");
    if(yyin==NULL)
    {
        printf("Cannot open input.c\n");
        return 1;
    }
    printf("\n%-20s | %s\n","TOKEN TYPE","LEXEME");
    printf("-----------------------------------\n");
    yylex();
    fclose(yyin);
    return 0;
}
int yywrap()
{
    return 1;
}