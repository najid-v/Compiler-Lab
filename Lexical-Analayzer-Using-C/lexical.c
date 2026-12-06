#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int flag;
int i;

char t[][12] = {
    "int", "float", "char", "include",
    "stdio", "if", "else", "while",
    "for", "return", "void", "main"
};

int main()
{
    FILE *fp;

    fp = fopen("input.c", "r");

    if (fp == NULL)
    {
        printf("File not opened");
        return 0;
    }

    char ch;
    char token[20];

    while ((ch = fgetc(fp)) != EOF)
    {
        if (ch == '+' || ch == '-' || ch == '*' ||
            ch == '/' || ch == '=')
        {
            printf("%c symbol\n", ch);
        }
        else if (ch == ' ' || ch == '\n')
        {
            continue;
        }
        else if (isalpha(ch) || ch == '_')
        {
            int i = 0;
            token[i++] = ch;
            ch = fgetc(fp);

            while (isalnum(ch))
            {
                token[i++] = ch;
                ch = fgetc(fp);
            }

            token[i] = '\0';
            ungetc(ch, fp);

            flag = 0;

            for (i = 0; i < 12; i++)
            {
                if (strcmp(token, t[i]) == 0)
                {
                    flag = 1;
                    break;
                }
                else
                {
                    flag = 0;
                }
            }

            if (flag == 1)
            {
                printf("%s keyword\n", token);
            }
            else
            {
                printf("%s identifier\n", token);
            }
        }
        else if (isdigit(ch))
        {
            int i = 0;

            while (isdigit(ch))
            {
                token[i++] = ch;
                ch = fgetc(fp);
            }

            token[i] = '\0';

            printf("%s digit\n", token);
        }
        else
        {
            printf("%c special character\n", ch);
        }
    }

    fclose(fp);
    return 0;
}